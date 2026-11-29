#define _GNU_SOURCE
#include <arpa/inet.h>
#include <curl/curl.h>
#include <errno.h>
#include <poll.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#define MAX_LINE 4096
#define IO_TIMEOUT_MS 100

typedef struct {
  const uint8_t *data;
  size_t size;
  size_t body_off;
  int listener;
  int kind;
} server_ctx;

static pthread_once_t curl_once = PTHREAD_ONCE_INIT;

static void init_curl(void)
{
  (void)curl_global_init(CURL_GLOBAL_DEFAULT);
}

static int make_listener(unsigned short *port)
{
  struct sockaddr_in addr;
  socklen_t len = sizeof(addr);
  int fd = socket(AF_INET, SOCK_STREAM, 0);
  int one = 1;
  if(fd < 0)
    return -1;
  (void)setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  addr.sin_port = 0;
  if(bind(fd, (struct sockaddr *)&addr, sizeof(addr)) || listen(fd, 1) ||
     getsockname(fd, (struct sockaddr *)&addr, &len)) {
    close(fd);
    return -1;
  }
  *port = ntohs(addr.sin_port);
  return fd;
}

static int accept_timed(int listener)
{
  struct pollfd pfd = {listener, POLLIN, 0};
  if(poll(&pfd, 1, IO_TIMEOUT_MS) <= 0)
    return -1;
  return accept(listener, NULL, NULL);
}

static int send_all(int fd, const void *buf, size_t len)
{
  const uint8_t *p = buf;
  while(len) {
    ssize_t n = send(fd, p, len, MSG_NOSIGNAL);
    if(n <= 0)
      return -1;
    p += n;
    len -= (size_t)n;
  }
  return 0;
}

static int read_line(int fd, char *out, size_t cap)
{
  size_t used = 0;
  while(used + 1 < cap) {
    struct pollfd pfd = {fd, POLLIN, 0};
    char ch;
    ssize_t n;
    if(poll(&pfd, 1, IO_TIMEOUT_MS) <= 0)
      return -1;
    n = recv(fd, &ch, 1, 0);
    if(n <= 0)
      return -1;
    out[used++] = ch;
    if(ch == '\n')
      break;
  }
  out[used] = '\0';
  return (int)used;
}

static int fuzz_reply(server_ctx *ctx, int fd, int code, const char *prefix,
                      unsigned stage)
{
  char head[160];
  size_t n = 0;
  size_t offset;
  int h = snprintf(head, sizeof(head), "%d %s", code, prefix);
  if(h < 0 || send_all(fd, head, (size_t)h))
    return -1;
  if(ctx->size) {
    offset = ((size_t)stage * 19u) % ctx->size;
    n = ctx->size - offset;
    if(n > 12)
      n = 12;
    if(send_all(fd, ctx->data + offset, n))
      return -1;
  }
  return send_all(fd, "\r\n", 2);
}

static void *http_server(void *opaque)
{
  static const uint8_t empty_response[] =
    "HTTP/1.1 200 OK\r\nContent-Length: 0\r\nConnection: close\r\n\r\n";
  server_ctx *ctx = opaque;
  int fd = accept_timed(ctx->listener);
  if(fd >= 0) {
    const uint8_t *response = ctx->size ? ctx->data : empty_response;
    size_t size = ctx->size ? ctx->size : sizeof(empty_response) - 1;
    (void)send_all(fd, response, size);
    shutdown(fd, SHUT_WR);
    close(fd);
  }
  return NULL;
}

static int ftp_command(server_ctx *ctx, int fd, const char *line,
                       unsigned short *data_port, int *data_listener,
                       unsigned *stage)
{
  if(!strncmp(line, "USER ", 5))
    return fuzz_reply(ctx, fd, 331, "Password required ", (*stage)++);
  if(!strncmp(line, "PASS ", 5))
    return fuzz_reply(ctx, fd, 230, "Logged in ", (*stage)++);
  if(!strncmp(line, "FEAT", 4)) {
    static const char features[] = "211-Features\r\n SIZE\r\n EPSV\r\n";
    if(send_all(fd, features, sizeof(features) - 1))
      return -1;
    return fuzz_reply(ctx, fd, 211, "End ", (*stage)++);
  }
  if(!strncmp(line, "SYST", 4))
    return fuzz_reply(ctx, fd, 215, "UNIX Type: L8 ", (*stage)++);
  if(!strncmp(line, "PWD", 3))
    return fuzz_reply(ctx, fd, 257, "\"/\" ", (*stage)++);
  if(!strncmp(line, "TYPE", 4) || !strncmp(line, "OPTS", 4))
    return fuzz_reply(ctx, fd, 200, "OK ", (*stage)++);
  if(!strncmp(line, "SIZE", 4))
    return fuzz_reply(ctx, fd, 213, "0 ", (*stage)++);
  if(!strncmp(line, "EPSV", 4)) {
    char reply[128];
    int n;
    *data_listener = make_listener(data_port);
    if(*data_listener < 0)
      return fuzz_reply(ctx, fd, 425, "No data listener ", (*stage)++);
    n = snprintf(reply, sizeof(reply),
                 "229 Entering Extended Passive Mode (|||%u|) ",
                 (unsigned)*data_port);
    if(send_all(fd, reply, (size_t)n))
      return -1;
    if(ctx->size) {
      size_t offset = ((size_t)(*stage)++ * 19u) % ctx->size;
      size_t len = ctx->size - offset;
      if(len > 12)
        len = 12;
      if(send_all(fd, ctx->data + offset, len))
        return -1;
    }
    return send_all(fd, "\r\n", 2);
  }
  if(!strncmp(line, "RETR", 4)) {
    int data_fd;
    (void)fuzz_reply(ctx, fd, 150, "Opening data connection ", (*stage)++);
    data_fd = *data_listener >= 0 ? accept_timed(*data_listener) : -1;
    if(data_fd >= 0) {
      if(ctx->size)
        (void)send_all(data_fd, ctx->data, ctx->size);
      shutdown(data_fd, SHUT_WR);
      close(data_fd);
    }
    if(*data_listener >= 0) {
      close(*data_listener);
      *data_listener = -1;
    }
    return fuzz_reply(ctx, fd, 226, "Transfer complete ", (*stage)++);
  }
  if(!strncmp(line, "QUIT", 4))
    return fuzz_reply(ctx, fd, 221, "Goodbye ", (*stage)++);
  return fuzz_reply(ctx, fd, 200, "OK ", (*stage)++);
}

static void *ftp_server(void *opaque)
{
  server_ctx *ctx = opaque;
  unsigned short data_port = 0;
  unsigned stage = 0;
  int fd = accept_timed(ctx->listener);
  int data_listener = -1;
  char line[MAX_LINE];
  if(fd < 0)
    return NULL;
  (void)fuzz_reply(ctx, fd, 220, "FTP service ready ", stage++);
  for(unsigned i = 0; i < 32; ++i) {
    if(read_line(fd, line, sizeof(line)) < 0)
      break;
    if(ftp_command(ctx, fd, line, &data_port, &data_listener, &stage))
      break;
    if(!strncmp(line, "QUIT", 4))
      break;
  }
  if(data_listener >= 0)
    close(data_listener);
  close(fd);
  return NULL;
}

static int smtp_reply(server_ctx *ctx, int fd, int code, const char *prefix,
                      unsigned stage)
{
  return fuzz_reply(ctx, fd, code, prefix, stage);
}

static int pop3_reply(server_ctx *ctx, int fd, const char *prefix,
                      unsigned stage)
{
  if(send_all(fd, "+OK ", 4) || send_all(fd, prefix, strlen(prefix)))
    return -1;
  if(ctx->size) {
    size_t off = ((size_t)stage * 19u) % ctx->size;
    size_t n = ctx->size - off;
    if(n > 12) n = 12;
    if(send_all(fd, ctx->data + off, n)) return -1;
  }
  return send_all(fd, "\r\n", 2);
}

static int imap_greeting(server_ctx *ctx, int fd)
{
  if(send_all(fd, "* OK IMAP4rev1 ", 15)) return -1;
  if(ctx->size) {
    size_t n = ctx->size > 12 ? 12 : ctx->size;
    if(send_all(fd, ctx->data, n)) return -1;
  }
  return send_all(fd, "\r\n", 2);
}

static void *pop3_server(void *opaque)
{
  server_ctx *ctx = opaque;
  int fd = accept_timed(ctx->listener);
  unsigned stage = 0;
  char line[MAX_LINE];
  if(fd < 0)
    return NULL;
  (void)pop3_reply(ctx, fd, "POP3 ready ", stage++);
  for(unsigned i = 0; i < 32; ++i) {
    if(read_line(fd, line, sizeof(line)) < 0)
      break;
    if(!strncmp(line, "CAPA", 4)) {
      static const char capa[] = "+OK capabilities\r\nUSER\r\nUIDL\r\nTOP\r\n.\r\n";
      if(send_all(fd, capa, sizeof(capa) - 1))
        break;
    }
    else if(!strncmp(line, "USER", 4)) {
      if(pop3_reply(ctx, fd, "user ", stage++)) break;
    }
    else if(!strncmp(line, "PASS", 4)) {
      if(pop3_reply(ctx, fd, "pass ", stage++)) break;
    }
    else if(!strncmp(line, "STAT", 4)) {
      if(pop3_reply(ctx, fd, "1 128 ", stage++)) break;
    }
    else if(!strncmp(line, "LIST", 4) || !strncmp(line, "UIDL", 4)) {
      static const char list[] = "+OK list\r\n1 128\r\n.\r\n";
      if(send_all(fd, list, sizeof(list) - 1)) break;
    }
    else if(!strncmp(line, "RETR", 4)) {
      if(pop3_reply(ctx, fd, "message ", stage++)) break;
      if(ctx->size && send_all(fd, ctx->data, ctx->size)) break;
      if(send_all(fd, "\r\n.\r\n", 5)) break;
    }
    else if(!strncmp(line, "QUIT", 4)) {
      (void)pop3_reply(ctx, fd, "bye ", stage++);
      break;
    }
    else if(pop3_reply(ctx, fd, " ", stage++))
      break;
  }
  close(fd);
  return NULL;
}

static void *imap_server(void *opaque)
{
  server_ctx *ctx = opaque;
  int fd = accept_timed(ctx->listener);
  unsigned stage = 0;
  char line[MAX_LINE];
  if(fd < 0)
    return NULL;
  if(imap_greeting(ctx, fd)) {
    close(fd);
    return NULL;
  }
  for(unsigned i = 0; i < 32; ++i) {
    char tag[40] = "A001";
    char command[40] = "NOOP";
    char response[256];
    if(read_line(fd, line, sizeof(line)) < 0)
      break;
    (void)sscanf(line, "%39s %39s", tag, command);
    if(!strcmp(command, "CAPABILITY")) {
      static const char caps[] = "* CAPABILITY IMAP4rev1 UIDPLUS\r\n";
      if(send_all(fd, caps, sizeof(caps) - 1)) break;
      snprintf(response, sizeof(response), "%s OK CAPABILITY complete\r\n", tag);
    }
    else if(!strcmp(command, "SELECT") || !strcmp(command, "EXAMINE")) {
      static const char selected[] = "* 1 EXISTS\r\n* 0 RECENT\r\n";
      if(send_all(fd, selected, sizeof(selected) - 1)) break;
      snprintf(response, sizeof(response), "* OK [UIDVALIDITY 1] stable\r\n%s OK SELECT complete\r\n", tag);
    }
    else if(!strcmp(command, "FETCH") || !strcmp(command, "UID")) {
      static const char fetched[] = "* 1 FETCH (UID 1 RFC822.SIZE 0)\r\n";
      if(send_all(fd, fetched, sizeof(fetched) - 1)) break;
      snprintf(response, sizeof(response), "%s OK FETCH complete\r\n", tag);
    }
    else if(!strcmp(command, "LOGOUT")) {
      static const char bye[] = "* BYE logging out\r\n";
      if(send_all(fd, bye, sizeof(bye) - 1)) break;
      snprintf(response, sizeof(response), "%s OK LOGOUT complete\r\n", tag);
    }
    else {
      snprintf(response, sizeof(response), "%s OK command complete ", tag);
      if(send_all(fd, response, strlen(response))) break;
      if(ctx->size) {
        size_t off = ((size_t)stage * 19u) % ctx->size;
        size_t n = ctx->size - off;
        if(n > 12) n = 12;
        if(send_all(fd, ctx->data + off, n)) break;
      }
      if(send_all(fd, "\r\n", 2)) break;
      continue;
    }
    if(send_all(fd, response, strlen(response))) break;
    stage++;
    if(!strcmp(command, "LOGOUT")) break;
  }
  close(fd);
  return NULL;
}

static void *ldap_server(void *opaque)
{
  static const uint8_t bind_ok[] = {0x30,0x0c,0x02,0x01,0x01,0x61,0x07,0x0a,0x01,0x00,0x04,0x00,0x04,0x00};
  static const uint8_t search_entry[] = {0x30,0x0c,0x02,0x01,0x02,0x64,0x07,0x04,0x00,0x30,0x03,0x30,0x01,0x00};
  static const uint8_t search_done[] = {0x30,0x0c,0x02,0x01,0x03,0x65,0x07,0x0a,0x01,0x00,0x04,0x00,0x04,0x00};
  server_ctx *ctx = opaque;
  int fd = accept_timed(ctx->listener);
  uint8_t request[8192];
  if(fd < 0) return NULL;
  (void)recv(fd, request, sizeof(request), 0);
  if(ctx->size) {
    uint8_t response[64];
    size_t n = ctx->size > 48 ? 48 : ctx->size;
    response[0]=0x30; response[1]=(uint8_t)(12+n); response[2]=0x02; response[3]=0x01; response[4]=0x01;
    response[5]=0x61; response[6]=(uint8_t)(7+n); response[7]=0x0a; response[8]=0x01; response[9]=(uint8_t)(ctx->data[0] % 8);
    response[10]=0x04; response[11]=0x00; response[12]=0x04; response[13]=(uint8_t)n;
    memcpy(response+14, ctx->data, n);
    (void)send_all(fd, response, 14+n);
  }
  else (void)send_all(fd, bind_ok, sizeof(bind_ok));
  (void)recv(fd, request, sizeof(request), 0);
  (void)send_all(fd, search_entry, sizeof(search_entry));
  (void)send_all(fd, search_done, sizeof(search_done));
  (void)recv(fd, request, sizeof(request), 0);
  close(fd);
  return NULL;
}

static void *smtp_server(void *opaque)
{
  server_ctx *ctx = opaque;
  unsigned stage = 0;
  int fd = accept_timed(ctx->listener);
  char line[MAX_LINE];
  if(fd < 0)
    return NULL;
  (void)smtp_reply(ctx, fd, 220, "localhost ESMTP ", stage++);
  for(unsigned i = 0; i < 32; ++i) {
    if(read_line(fd, line, sizeof(line)) < 0)
      break;
    if(!strncmp(line, "EHLO", 4) || !strncmp(line, "HELO", 4)) {
      static const char features[] = "250-localhost\r\n250-SIZE 65535\r\n";
      if(send_all(fd, features, sizeof(features) - 1))
        break;
      if(smtp_reply(ctx, fd, 250, "HELP ", stage++))
        break;
    }
    else if(!strncmp(line, "MAIL FROM:", 10) ||
            !strncmp(line, "RCPT TO:", 8)) {
      if(smtp_reply(ctx, fd, 250, "OK ", stage++))
        break;
    }
    else if(!strncmp(line, "DATA", 4)) {
      if(smtp_reply(ctx, fd, 354, "End data with <CR><LF>.<CR><LF> ", stage++))
        break;
      do {
        if(read_line(fd, line, sizeof(line)) < 0)
          goto done;
      } while(strcmp(line, ".\r\n") && strcmp(line, ".\n"));
      if(smtp_reply(ctx, fd, 250, "Message accepted ", stage++))
        break;
    }
    else if(!strncmp(line, "QUIT", 4)) {
      (void)smtp_reply(ctx, fd, 221, "Bye ", stage++);
      break;
    }
    else if(smtp_reply(ctx, fd, 250, "OK ", stage++))
      break;
  }
done:
  close(fd);
  return NULL;
}

static size_t discard_body(char *ptr, size_t size, size_t nmemb, void *userdata)
{
  (void)ptr;
  (void)userdata;
  return size * nmemb;
}

static size_t read_body(char *ptr, size_t size, size_t nmemb, void *userdata)
{
  server_ctx *ctx = userdata;
  size_t available = ctx->size - ctx->body_off;
  size_t cap = size * nmemb;
  if(available > cap)
    available = cap;
  if(available)
    memcpy(ptr, ctx->data + ctx->body_off, available);
  ctx->body_off += available;
  return available;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
  unsigned short port = 0;
  int listener;
  int rc;
  pthread_t server_thread;
  server_ctx ctx;
  CURL *curl;
  CURLcode result;
  char url[128];
  struct curl_slist *recipients = NULL;
  if(size > 65535)
    return 0;
  pthread_once(&curl_once, init_curl);
  listener = make_listener(&port);
  if(listener < 0)
    return 0;
  ctx.data = data;
  ctx.size = size;
  ctx.body_off = 0;
  ctx.listener = listener;
#if defined(CURL_FUZZ_HTTP)
  ctx.kind = 0;
  rc = pthread_create(&server_thread, NULL, http_server, &ctx);
#elif defined(CURL_FUZZ_FTP)
  ctx.kind = 1;
  rc = pthread_create(&server_thread, NULL, ftp_server, &ctx);
#elif defined(CURL_FUZZ_POP3)
  ctx.kind = 3;
  rc = pthread_create(&server_thread, NULL, pop3_server, &ctx);
#elif defined(CURL_FUZZ_IMAP)
  ctx.kind = 4;
  rc = pthread_create(&server_thread, NULL, imap_server, &ctx);
#elif defined(CURL_FUZZ_LDAP)
  ctx.kind = 5;
  rc = pthread_create(&server_thread, NULL, ldap_server, &ctx);
#else
  ctx.kind = 2;
  rc = pthread_create(&server_thread, NULL, smtp_server, &ctx);
#endif
  if(rc) {
    close(listener);
    return 0;
  }
  curl = curl_easy_init();
  if(curl) {
#if defined(CURL_FUZZ_HTTP)
    snprintf(url, sizeof(url), "http://127.0.0.1:%u/", (unsigned)port);
    curl_easy_setopt(curl, CURLOPT_PROTOCOLS_STR, "http");
    curl_easy_setopt(curl, CURLOPT_HTTPGET, 1L);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, discard_body);
#elif defined(CURL_FUZZ_FTP)
    snprintf(url, sizeof(url), "ftp://127.0.0.1:%u/file", (unsigned)port);
    curl_easy_setopt(curl, CURLOPT_PROTOCOLS_STR, "ftp");
    curl_easy_setopt(curl, CURLOPT_USERNAME, "fuzz");
    curl_easy_setopt(curl, CURLOPT_PASSWORD, "fuzz");
    curl_easy_setopt(curl, CURLOPT_FTP_USE_EPSV, 1L);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, discard_body);
#elif defined(CURL_FUZZ_POP3)
    snprintf(url, sizeof(url), "pop3://127.0.0.1:%u/1", (unsigned)port);
    curl_easy_setopt(curl, CURLOPT_PROTOCOLS_STR, "pop3");
    curl_easy_setopt(curl, CURLOPT_USERNAME, "fuzz");
    curl_easy_setopt(curl, CURLOPT_PASSWORD, "fuzz");
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, discard_body);
#elif defined(CURL_FUZZ_IMAP)
    snprintf(url, sizeof(url), "imap://127.0.0.1:%u/INBOX;UID=1", (unsigned)port);
    curl_easy_setopt(curl, CURLOPT_PROTOCOLS_STR, "imap");
    curl_easy_setopt(curl, CURLOPT_USERNAME, "fuzz");
    curl_easy_setopt(curl, CURLOPT_PASSWORD, "fuzz");
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, discard_body);
#elif defined(CURL_FUZZ_LDAP)
    snprintf(url, sizeof(url), "ldap://127.0.0.1:%u/dc=example,dc=invalid?cn?sub?(objectClass=*)", (unsigned)port);
    curl_easy_setopt(curl, CURLOPT_PROTOCOLS_STR, "ldap");
    curl_easy_setopt(curl, CURLOPT_USERNAME, "cn=fuzz,dc=example,dc=invalid");
    curl_easy_setopt(curl, CURLOPT_PASSWORD, "fuzz");
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, discard_body);
#else
    snprintf(url, sizeof(url), "smtp://127.0.0.1:%u/", (unsigned)port);
    curl_easy_setopt(curl, CURLOPT_PROTOCOLS_STR, "smtp");
    curl_easy_setopt(curl, CURLOPT_MAIL_FROM, "<fuzz@example.invalid>");
    recipients = curl_slist_append(recipients, "<sink@example.invalid>");
    curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);
    curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);
    curl_easy_setopt(curl, CURLOPT_READFUNCTION, read_body);
    curl_easy_setopt(curl, CURLOPT_READDATA, &ctx);
    curl_easy_setopt(curl, CURLOPT_INFILESIZE_LARGE, (curl_off_t)size);
#endif
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT_MS, 100L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, 250L);
    curl_easy_setopt(curl, CURLOPT_FRESH_CONNECT, 1L);
    curl_easy_setopt(curl, CURLOPT_FORBID_REUSE, 1L);
    result = curl_easy_perform(curl);
    (void)result;
    curl_easy_cleanup(curl);
    curl_slist_free_all(recipients);
  }
  pthread_join(server_thread, NULL);
  close(listener);
  return 0;
}

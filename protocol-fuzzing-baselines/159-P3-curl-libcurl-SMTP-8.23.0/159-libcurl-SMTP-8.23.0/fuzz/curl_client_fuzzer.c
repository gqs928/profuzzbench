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

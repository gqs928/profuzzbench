#include <setjmp.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include "../source/rdesktop/mcs.c"
#include "../source/rdesktop/asn.c"
#include "../source/rdesktop/stream.c"

char g_codepage[16] = "UTF-8";
VCHANNEL g_channels[1];
unsigned int g_num_channels;

static jmp_buf rejected_packet;
static STREAM input_stream;
static int direct_tcp_fd = -1;
static int direct_tcp_peer = -1;
static unsigned long direct_tcp_connections;
static unsigned long direct_tcp_packets;
static unsigned long direct_tcp_errors;

static int send_all(int fd, const unsigned char *data, size_t length)
{
    size_t sent = 0;
    while (sent < length)
    {
        ssize_t n = send(fd, data + sent, length - sent, 0);
        if (n > 0) { sent += (size_t)n; continue; }
        if (n < 0 && errno == EINTR) continue;
        return -1;
    }
    return 0;
}

static int recv_all(int fd, unsigned char *data, size_t length)
{
    size_t received = 0;
    while (received < length)
    {
        ssize_t n = recv(fd, data + received, length - received, 0);
        if (n > 0) { received += (size_t)n; continue; }
        if (n < 0 && errno == EINTR) continue;
        return -1;
    }
    return 0;
}

static int direct_tcp_init(void)
{
    int listener;
    struct sockaddr_in address;
    socklen_t address_length = sizeof(address);

    listener = socket(AF_INET, SOCK_STREAM, 0);
    if (listener < 0) return -1;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    address.sin_port = 0;
    if (bind(listener, (struct sockaddr *)&address, sizeof(address)) < 0 ||
        listen(listener, 1) < 0 ||
        getsockname(listener, (struct sockaddr *)&address, &address_length) < 0)
    {
        close(listener);
        return -1;
    }
    direct_tcp_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (direct_tcp_fd < 0 || connect(direct_tcp_fd, (struct sockaddr *)&address,
                                     sizeof(address)) < 0)
    {
        if (direct_tcp_fd >= 0) close(direct_tcp_fd);
        direct_tcp_fd = -1;
        close(listener);
        return -1;
    }
    direct_tcp_peer = accept(listener, NULL, NULL);
    close(listener);
    if (direct_tcp_peer < 0)
    {
        close(direct_tcp_fd);
        direct_tcp_fd = -1;
        return -1;
    }
    direct_tcp_connections++;
    return 0;
}

void *xmalloc(int size)
{
    return malloc((size_t)size);
}

void *xrealloc(void *ptr, size_t size)
{
    return realloc(ptr, size ? size : 1);
}

void xfree(void *ptr)
{
    free(ptr);
}

void logger(log_subject_t subject, log_level_t level, char *format, ...)
{
    (void)subject;
    (void)level;
    (void)format;
}

void _rdp_protocol_error(const char *file, int line, const char *func,
                         const char *message, STREAM stream)
{
    (void)file;
    (void)line;
    (void)func;
    (void)message;
    (void)stream;
    longjmp(rejected_packet, 1);
}

STREAM iso_recv(RD_BOOL *is_fastpath, uint8 *fastpath_hdr)
{
    *is_fastpath = False;
    *fastpath_hdr = 0;
    if (direct_tcp_fd >= 0)
    {
        unsigned char *buffer = malloc(65536);
        uint32_t frame_length;
        if (buffer == NULL) return NULL;
        if (recv_all(direct_tcp_fd, (unsigned char *)&frame_length, sizeof(frame_length)) < 0)
        {
            free(buffer);
            direct_tcp_errors++;
            return NULL;
        }
        frame_length = ntohl(frame_length);
        if (frame_length > 65536 || recv_all(direct_tcp_fd, buffer, frame_length) < 0)
        {
            free(buffer);
            direct_tcp_errors++;
            return NULL;
        }
        input_stream = s_inherit(buffer, frame_length);
        input_stream->end = input_stream->data + frame_length;
        direct_tcp_packets++;
    }
    return input_stream;
}

STREAM iso_init(int length)
{
    (void)length;
    return NULL;
}

void iso_send(STREAM stream)
{
    (void)stream;
}

RD_BOOL iso_connect(char *server, char *username, char *domain, char *password,
                    RD_BOOL reconnect, uint32 *selected_protocol)
{
    (void)server;
    (void)username;
    (void)domain;
    (void)password;
    (void)reconnect;
    (void)selected_protocol;
    return False;
}

void iso_disconnect(void)
{
}

void iso_reset_state(void)
{
}

void sec_process_mcs_data(STREAM stream)
{
    stream->p = stream->end;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    unsigned char *copy;
    int direct_mode = getenv("RDESKTOP_DIRECT_TCP") != NULL;

    if (size > 65536)
        return 0;

    if (direct_mode)
    {
        uint32_t frame_length = htonl((uint32_t)size);
        if ((direct_tcp_fd < 0 && direct_tcp_init() < 0) ||
            send_all(direct_tcp_peer, (const unsigned char *)&frame_length,
                     sizeof(frame_length)) < 0 || send_all(direct_tcp_peer, data, size) < 0)
        {
            direct_tcp_errors++;
            return 0;
        }
    }
    else
    {
        copy = malloc(size ? size : 1);
        if (copy == NULL) abort();
        if (size) memcpy(copy, data, size);
        input_stream = s_inherit(copy, (unsigned int)size);
        input_stream->end = input_stream->data + size;
    }
    if (setjmp(rejected_packet) == 0)
        (void)mcs_recv_connect_response(NULL);

    s_free(input_stream);
    input_stream = NULL;
    return 0;
}

__attribute__((destructor)) static void close_direct_tcp(void)
{
    if (direct_tcp_fd >= 0) close(direct_tcp_fd);
    if (direct_tcp_peer >= 0) close(direct_tcp_peer);
}

__attribute__((destructor)) static void report_direct_tcp_counters(void)
{
    if (getenv("RDESKTOP_DIRECT_TCP") != NULL)
        fprintf(stderr, "direct_rdp_tcp connections=%lu mcs_packets=%lu transport_errors=%lu\n",
                direct_tcp_connections, direct_tcp_packets, direct_tcp_errors);
}

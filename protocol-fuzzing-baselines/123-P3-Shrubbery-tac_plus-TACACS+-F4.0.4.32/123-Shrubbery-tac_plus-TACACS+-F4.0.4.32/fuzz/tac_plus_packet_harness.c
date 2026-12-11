#include "tac_plus.h"
#include "tac_plus_packet_harness.h"

#include <errno.h>
#include <arpa/inet.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>

struct session session;
int debug;
static int tcp_listener = -1;
static int tcp_client = -1;
static int tcp_target = -1;
static unsigned long long tcp_connections;
static unsigned long long tcp_frames;
static unsigned long long tcp_accepted;
static unsigned long long tcp_rejected;

static int tcp_pair_init(void)
{
    struct sockaddr_in address;
    socklen_t address_len = sizeof(address);

    tcp_listener = socket(AF_INET, SOCK_STREAM, 0);
    if (tcp_listener < 0)
        return -1;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    address.sin_port = 0;
    if (bind(tcp_listener, (struct sockaddr *)&address, sizeof(address)) != 0 ||
        listen(tcp_listener, 1) != 0 ||
        getsockname(tcp_listener, (struct sockaddr *)&address, &address_len) != 0)
        return -1;

    tcp_client = socket(AF_INET, SOCK_STREAM, 0);
    if (tcp_client < 0 || connect(tcp_client, (struct sockaddr *)&address, sizeof(address)) != 0)
        return -1;
    tcp_target = accept(tcp_listener, NULL, NULL);
    if (tcp_target < 0)
        return -1;
    tcp_connections++;
    session.sock = tcp_target;
    session.peer = (char *)"fuzz-peer";
    session.peerip = (char *)"127.0.0.1";
    session.key = (char *)"fuzz-secret";
    memcpy(session.port, "49", 3);
    debug = 0;
    return 0;
}

char *tac_malloc(int size)
{
    if (size <= 0)
        size = 1;
    return malloc((size_t)size);
}

char *cfg_get_host_key(char *peer)
{
    (void)peer;
    return NULL;
}

void report(int priority, char *fmt, ...)
{
    (void)priority;
    (void)fmt;
}

char *summarise_incoming_packet_type(u_char *packet)
{
    (void)packet;
    return "TACACS+ packet";
}

/* These packet.c helpers are only reached by response/debug paths.  The
 * target exercises read_packet() with debug disabled, so keep those paths
 * linkable without pulling in the server's terminal-formatting code. */
void dump_nas_pak(u_char *packet)
{
    (void)packet;
}

void dump_tacacs_pak(u_char *packet)
{
    (void)packet;
}

char *summarise_outgoing_packet_type(u_char *packet)
{
    (void)packet;
    return "TACACS+ response";
}

static int write_all(int fd, const uint8_t *data, size_t size)
{
    size_t offset = 0;

    while (offset < size) {
        ssize_t n = write(fd, data + offset, size - offset);
        if (n < 0) {
            if (errno == EINTR)
                continue;
            return -1;
        }
        if (n == 0)
            return -1;
        offset += (size_t)n;
    }
    return 0;
}

int tacplus_process_packet(const uint8_t *data, size_t size)
{
    u_char *packet;
    uint8_t discard[4096];
    ssize_t n;

    if (size > 65536)
        return 0;
    if (tcp_client < 0 && tcp_pair_init() != 0)
        return -1;

    session.seq_no = 0;
    session.last_exch = 0;
    if (write_all(tcp_client, data, size) != 0)
        return -1;
    tcp_frames++;

    packet = read_packet();
    /* Malformed headers can declare a shorter packet than the bytes sent.
     * Drain any remainder so it cannot become the next fuzz input. */
    while ((n = recv(tcp_target, discard, sizeof(discard), MSG_DONTWAIT)) > 0)
        ;
    if (packet == NULL) {
        tcp_rejected++;
        return 0;
    }
    tcp_accepted++;
    free(packet);
    return 1;
}

__attribute__((destructor)) static void tacplus_tcp_report(void)
{
    fprintf(stderr, "TCP_INGRESS connections=%llu frames=%llu accepted=%llu rejected=%llu\n",
            tcp_connections, tcp_frames, tcp_accepted, tcp_rejected);
    if (tcp_target >= 0) close(tcp_target);
    if (tcp_client >= 0) close(tcp_client);
    if (tcp_listener >= 0) close(tcp_listener);
}

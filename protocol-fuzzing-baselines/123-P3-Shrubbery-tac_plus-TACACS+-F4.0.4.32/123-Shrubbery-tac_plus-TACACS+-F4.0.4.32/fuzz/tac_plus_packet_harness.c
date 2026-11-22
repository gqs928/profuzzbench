#include "tac_plus.h"
#include "tac_plus_packet_harness.h"

#include <errno.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

struct session session;
int debug;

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
    int sockets[2];
    u_char *packet;

    if (size > 65536)
        return 0;
    if (socketpair(AF_UNIX, SOCK_STREAM, 0, sockets) != 0)
        return -1;

    memset(&session, 0, sizeof(session));
    session.sock = sockets[0];
    session.peer = (char *)"fuzz-peer";
    session.peerip = (char *)"127.0.0.1";
    session.key = (char *)"fuzz-secret";
    memcpy(session.port, "49", 3);
    debug = 0;

    if (write_all(sockets[1], data, size) != 0) {
        close(sockets[0]);
        close(sockets[1]);
        return -1;
    }

    packet = read_packet();
    close(sockets[0]);
    close(sockets[1]);
    if (packet == NULL)
        return 0;
    free(packet);
    return 1;
}

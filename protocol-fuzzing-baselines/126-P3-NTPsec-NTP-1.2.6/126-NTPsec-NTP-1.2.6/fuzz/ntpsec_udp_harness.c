/*
 * Send each fuzz input through a persistent loopback UDP client/server pair,
 * then call NTPsec 1.2.6's original static parse_packet() on the received
 * datagram.  The parser implementation is included unchanged from upstream.
 */
#define _DEFAULT_SOURCE
#include <arpa/inet.h>
#include <errno.h>
#include <netinet/in.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#define NTPSEC_FUZZ_PARSE_PACKET_ONLY 1
#include "ntp_proto.c"

#include "ntpsec_udp_harness.h"

static int client_fd = -1;
static int target_fd = -1;
static unsigned long long udp_frames;
static unsigned long long accepted;
static unsigned long long rejected;
static unsigned long long outside;
static unsigned long long infrastructure_errors;

static int
udp_pair_init(void)
{
    struct sockaddr_in target;
    struct timeval timeout = { .tv_sec = 2, .tv_usec = 0 };
    socklen_t target_len = sizeof(target);

    target_fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (target_fd < 0)
        return -1;
    memset(&target, 0, sizeof(target));
    target.sin_family = AF_INET;
    target.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    target.sin_port = 0;
    if (bind(target_fd, (struct sockaddr *)&target, sizeof(target)) != 0 ||
        getsockname(target_fd, (struct sockaddr *)&target, &target_len) != 0 ||
        setsockopt(target_fd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) != 0)
        return -1;

    client_fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (client_fd < 0 || connect(client_fd, (struct sockaddr *)&target, sizeof(target)) != 0 ||
        setsockopt(client_fd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) != 0)
        return -1;
    return 0;
}

int
ntpsec_udp_parse_one(const uint8_t *data, size_t size)
{
    struct sockaddr_in peer;
    socklen_t peer_len = sizeof(peer);
    struct recvbuf rbuf;
    uint8_t received[sizeof(rbuf.recv_buffer)];
    uint32_t response;
    uint32_t client_response;
    ssize_t count;
    int result;

    if (size > sizeof(rbuf.recv_buffer)) {
        outside++;
        return NTPSEC_INPUT_OUTSIDE_RECVBUF;
    }
    if ((client_fd < 0 && udp_pair_init() != 0) ||
        send(client_fd, data, size, 0) != (ssize_t)size) {
        infrastructure_errors++;
        return NTPSEC_INPUT_INFRA_ERROR;
    }
    count = recvfrom(target_fd, received, sizeof(received), 0,
                     (struct sockaddr *)&peer, &peer_len);
    if (count < 0) {
        infrastructure_errors++;
        return NTPSEC_INPUT_INFRA_ERROR;
    }
    udp_frames++;

    memset(&rbuf, 0, sizeof(rbuf));
    if (count != 0)
        memcpy(rbuf.recv_buffer, received, (size_t)count);
    rbuf.recv_length = (size_t)count;
    result = parse_packet(&rbuf) ? NTPSEC_INPUT_ACCEPTED : NTPSEC_INPUT_REJECTED;
    if (result == NTPSEC_INPUT_ACCEPTED)
        accepted++;
    else
        rejected++;

    response = htonl((uint32_t)result);
    if (sendto(target_fd, &response, sizeof(response), 0,
               (struct sockaddr *)&peer, peer_len) != (ssize_t)sizeof(response) ||
        recv(client_fd, &client_response, sizeof(client_response), 0) !=
            (ssize_t)sizeof(client_response) ||
        (int32_t)ntohl(client_response) != result) {
        infrastructure_errors++;
        return NTPSEC_INPUT_INFRA_ERROR;
    }
    return result;
}

__attribute__((destructor)) static void
report_and_close_udp_pair(void)
{
    fprintf(stderr,
            "UDP_INGRESS frames=%llu accepted=%llu rejected=%llu outside=%llu infrastructure_errors=%llu\n",
            udp_frames, accepted, rejected, outside, infrastructure_errors);
    if (client_fd >= 0)
        close(client_fd);
    if (target_fd >= 0)
        close(target_fd);
}

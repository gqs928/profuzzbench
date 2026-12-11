#include "config.h"
#include "sysincl.h"
#include "ntp.h"

#define NTP_MIN_COMPAT_VERSION 1
#define NTP_MAX_COMPAT_VERSION NTP_VERSION

#include <arpa/inet.h>
#include <errno.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#define CHRONY_FUZZ_PARSE_PACKET_ONLY 1
#include "../upstream/ntp_core.c"

#include "chrony_ntp_packet_harness.h"

static int udp_client = -1;
static int udp_target = -1;
static unsigned long long udp_frames;
static unsigned long long udp_accepted;
static unsigned long long udp_rejected;
static unsigned long long udp_outside;

static int udp_pair_init(void)
{
    struct sockaddr_in address;
    socklen_t address_len = sizeof(address);

    udp_target = socket(AF_INET, SOCK_DGRAM, 0);
    if (udp_target < 0)
        return -1;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    address.sin_port = 0;
    if (bind(udp_target, (struct sockaddr *)&address, sizeof(address)) != 0 ||
        getsockname(udp_target, (struct sockaddr *)&address, &address_len) != 0)
        return -1;
    udp_client = socket(AF_INET, SOCK_DGRAM, 0);
    if (udp_client < 0 || connect(udp_client, (struct sockaddr *)&address, sizeof(address)) != 0)
        return -1;
    return 0;
}

int chrony_parse_ntp_packet(const uint8_t *data, size_t size,
                            NTP_PacketInfo *info)
{
    NTP_Packet packet;
    NTP_PacketInfo local_info;
    uint8_t received[sizeof(packet)];
    int result;
    ssize_t count;
    uint32_t response;
    uint32_t client_response;
    struct sockaddr_in peer;
    socklen_t peer_len = sizeof(peer);

    if (size > sizeof(packet))
        return -1;

    if (udp_client < 0 && udp_pair_init() != 0)
        return -1;
    if (send(udp_client, data, size, 0) != (ssize_t)size)
        return -1;
    count = recvfrom(udp_target, received, sizeof(received), 0,
                     (struct sockaddr *)&peer, &peer_len);
    if (count < 0)
        return -1;
    udp_frames++;

    memset(&packet, 0, sizeof(packet));
    if (count != 0)
        memcpy(&packet, received, (size_t)count);
    if (info == NULL)
        info = &local_info;
    memset(info, 0, sizeof(*info));

    result = parse_packet(&packet, (int)count, info);
    if (result > 0)
        udp_accepted++;
    else if (result == 0)
        udp_rejected++;
    else
        udp_outside++;
    response = htonl((uint32_t)result);
    if (sendto(udp_target, &response, sizeof(response), 0,
               (struct sockaddr *)&peer, peer_len) != (ssize_t)sizeof(response) ||
        recv(udp_client, &client_response, sizeof(client_response), 0) != (ssize_t)sizeof(client_response))
        return -1;
    return (int32_t)ntohl(client_response);
}

__attribute__((destructor)) static void chrony_udp_report(void)
{
    fprintf(stderr, "UDP_INGRESS frames=%llu accepted=%llu rejected=%llu outside=%llu\n",
            udp_frames, udp_accepted, udp_rejected, udp_outside);
    if (udp_client >= 0) close(udp_client);
    if (udp_target >= 0) close(udp_target);
}

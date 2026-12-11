#include <arpa/inet.h>
#include <errno.h>
#include <netinet/in.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
#include "direct_udp_fuzz.h"

int MbedTLS_DTLS_ServerParserOneInput(const uint8_t *Data, size_t Size);

static int client_socket = -1;
static int server_socket = -1;
static struct sockaddr_in server_address;
static struct sockaddr_storage current_peer;
static socklen_t current_peer_len;
static unsigned long long input_count;
static unsigned long long udp_sent;
static unsigned long long udp_received;
static unsigned long long target_calls;
static unsigned long long outbound_records;
static unsigned long long client_responses;
static unsigned long long socket_errors;

static int initialize_sockets(void)
{
    socklen_t address_len = sizeof(server_address);
    struct timeval timeout = {0, 1000};
    if (server_socket >= 0) return 0;
    server_socket = socket(AF_INET, SOCK_DGRAM, 0);
    client_socket = socket(AF_INET, SOCK_DGRAM, 0);
    if (server_socket < 0 || client_socket < 0) return -1;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    server_address.sin_port = 0;
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) != 0 ||
        getsockname(server_socket, (struct sockaddr *)&server_address, &address_len) != 0 ||
        setsockopt(client_socket, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) != 0) {
        socket_errors++;
        return -1;
    }
    return 0;
}

void direct_udp_set_peer(int fd, const void *peer, size_t peer_len)
{
    server_socket = fd;
    current_peer_len = (socklen_t)peer_len;
    memcpy(&current_peer, peer, peer_len);
}

int direct_udp_send(void *ctx, const unsigned char *buf, size_t len)
{
    ssize_t sent;
    (void)ctx;
    if (server_socket < 0 || current_peer_len == 0) return -1;
    sent = sendto(server_socket, buf, len, 0,
                  (struct sockaddr *)&current_peer, current_peer_len);
    if (sent < 0 || (size_t)sent != len) {
        socket_errors++;
        return -1;
    }
    outbound_records++;
    return (int)sent;
}

int LLVMFuzzerTestOneInput(const uint8_t *Data, size_t Size)
{
    unsigned char received[65535];
    struct sockaddr_storage peer;
    socklen_t peer_len = sizeof(peer);
    ssize_t amount;
    int rounds = 0;
    input_count++;
    if (initialize_sockets() != 0 || Size > sizeof(received)) {
        socket_errors++;
        return 0;
    }
    if (sendto(client_socket, Data, Size, 0,
               (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        socket_errors++;
        return 0;
    }
    udp_sent++;
    amount = recvfrom(server_socket, received, sizeof(received), 0,
                      (struct sockaddr *)&peer, &peer_len);
    if (amount < 0) {
        socket_errors++;
        return 0;
    }
    udp_received++;
    current_peer_len = peer_len;
    memcpy(&current_peer, &peer, peer_len);
    direct_udp_set_peer(server_socket, &peer, peer_len);
    target_calls++;
    MbedTLS_DTLS_ServerParserOneInput(received, (size_t)amount);
    while (rounds++ < 8) {
        amount = recvfrom(client_socket, received, sizeof(received), MSG_DONTWAIT, NULL, NULL);
        if (amount < 0) {
            if (errno != EAGAIN && errno != EWOULDBLOCK) socket_errors++;
            break;
        }
        client_responses++;
    }
    if (input_count % 10000 == 0) {
        fprintf(stderr, "MBEDTLS_DTLS_DIRECT inputs=%llu udp_sent=%llu udp_received=%llu "
                "target_calls=%llu outbound=%llu client_responses=%llu socket_errors=%llu\n",
                input_count, udp_sent, udp_received, target_calls, outbound_records,
                client_responses, socket_errors);
        fflush(stderr);
    }
    return 0;
}

__attribute__((destructor)) static void print_final_metrics(void)
{
    fprintf(stderr, "MBEDTLS_DTLS_DIRECT_FINAL inputs=%llu udp_sent=%llu udp_received=%llu "
            "target_calls=%llu outbound=%llu client_responses=%llu socket_errors=%llu\n",
            input_count, udp_sent, udp_received, target_calls, outbound_records,
            client_responses, socket_errors);
}

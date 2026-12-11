#include "../upstream/tac_plus-ng/headers.h"

#include "tac_plus_ng_packet_harness.h"

#include "../upstream/tac_plus-ng/packet.c"

#include <arpa/inet.h>
#include <errno.h>
#include <netinet/in.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

static int tcp_listener = -1;
static int tcp_client = -1;
static int tcp_target = -1;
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
    return tcp_target < 0 ? -1 : 0;
}

static int write_all(int fd, const uint8_t *data, size_t size)
{
    size_t offset = 0;
    while (offset < size) {
        ssize_t n = send(fd, data + offset, size - offset, MSG_NOSIGNAL);
        if (n < 0 && errno == EINTR)
            continue;
        if (n <= 0)
            return -1;
        offset += (size_t)n;
    }
    return 0;
}

static int read_all(int fd, uint8_t *data, size_t size)
{
    size_t offset = 0;
    while (offset < size) {
        ssize_t n = recv(fd, data + offset, size - offset, 0);
        if (n < 0 && errno == EINTR)
            continue;
        if (n <= 0)
            return -1;
        offset += (size_t)n;
    }
    return 0;
}

static int validate_packet_payload(const uint8_t *data, size_t size)
{
    struct context ctx;
    tac_host host;
    tac_pak *input;
    uint32_t data_length;
    int bogus;

    if (data == NULL || size < TAC_PLUS_HDR_SIZE || size > TAC_PLUS_HDR_SIZE + 65535)
        return -1;
    if ((data[0] & TAC_PLUS_MAJOR_VER_MASK) != TAC_PLUS_MAJOR_VER)
        return -1;

    memcpy(&data_length, data + 8, sizeof(data_length));
    data_length = ntohl(data_length);
    if (data_length > 65535 || size != TAC_PLUS_HDR_SIZE + data_length)
        return -1;
    if (data[1] != TAC_PLUS_AUTHEN && data[1] != TAC_PLUS_AUTHOR && data[1] != TAC_PLUS_ACCT)
        return -1;

    memset(&ctx, 0, sizeof(ctx));
    memset(&host, 0, sizeof(host));
    ctx.host = &host;

    /* Match tac_read()'s allocation: fixed tac_pak plus the wire body length. */
    input = calloc(1, sizeof(*input) + data_length);
    if (input == NULL)
        return -1;
    input->length = (ssize_t)size;
    input->offset = (ssize_t)size;
    memcpy(&input->pak.tac, data, size);
    ctx.in = input;

    switch (input->pak.tac.type) {
    case TAC_PLUS_AUTHEN:
        bogus = authen_pak_looks_bogus(&ctx);
        break;
    case TAC_PLUS_AUTHOR:
        bogus = author_pak_looks_bogus(&ctx);
        break;
    case TAC_PLUS_ACCT:
        bogus = accounting_pak_looks_bogus(&ctx);
        break;
    default:
        free(input);
        return -1;
    }

    free(input);
    return bogus ? 0 : 1;
}

int tacplus_ng_validate_packet(const uint8_t *data, size_t size)
{
    uint32_t network_size;
    uint32_t response;
    uint32_t received_size;
    uint8_t *packet;
    int result;

    if (size > TAC_PLUS_HDR_SIZE + 65535)
        return -1;
    if (tcp_client < 0 && tcp_pair_init() != 0)
        return -1;
    network_size = htonl((uint32_t)size);
    if (write_all(tcp_client, (const uint8_t *)&network_size, sizeof(network_size)) != 0 ||
        write_all(tcp_client, data, size) != 0 ||
        read_all(tcp_target, (uint8_t *)&received_size, sizeof(received_size)) != 0)
        return -1;
    size = ntohl(received_size);
    if (size > TAC_PLUS_HDR_SIZE + 65535)
        return -1;
    packet = malloc(size == 0 ? 1 : size);
    if (packet == NULL)
        return -1;
    if (read_all(tcp_target, packet, size) != 0) {
        free(packet);
        return -1;
    }
    tcp_frames++;
    result = validate_packet_payload(packet, size);
    free(packet);
    if (result > 0)
        tcp_accepted++;
    else
        tcp_rejected++;
    response = htonl((uint32_t)result);
    if (write_all(tcp_target, (const uint8_t *)&response, sizeof(response)) != 0 ||
        read_all(tcp_client, (uint8_t *)&response, sizeof(response)) != 0)
        return -1;
    return (int32_t)ntohl(response);
}

__attribute__((destructor)) static void tacplus_ng_tcp_report(void)
{
    fprintf(stderr, "TCP_INGRESS frames=%llu accepted=%llu rejected=%llu\n",
            tcp_frames, tcp_accepted, tcp_rejected);
    if (tcp_target >= 0) close(tcp_target);
    if (tcp_client >= 0) close(tcp_client);
    if (tcp_listener >= 0) close(tcp_listener);
}

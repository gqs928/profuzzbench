#define _DEFAULT_SOURCE
#define _POSIX_C_SOURCE 200809L

#include <arpa/inet.h>
#include <errno.h>
#include <netinet/in.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

#define LLVMFuzzerInitialize open5gs_diam_parser_initialize
#define LLVMFuzzerTestOneInput open5gs_diam_parser_test_one
#include "diameter-s6a-message-fuzz.c"
#undef LLVMFuzzerInitialize
#undef LLVMFuzzerTestOneInput

int LLVMFuzzerInitialize(int *argc, char ***argv);
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size);

static _Atomic uint64_t accepted_connections;
static _Atomic uint64_t client_transactions;
static _Atomic uint64_t parsed_frames;
static _Atomic uint64_t framing_rejected;
static _Atomic uint64_t dictionary_accepted;
static _Atomic uint64_t dictionary_rejected;
static _Atomic uint16_t server_port;

static void die(const char *message)
{
    perror(message);
    abort();
}

static int read_all(int fd, uint8_t *buffer, size_t capacity, size_t *received)
{
    *received = 0;
    while (*received < capacity) {
        ssize_t n = recv(fd, buffer + *received, capacity - *received, 0);
        if (n == 0) return 0;
        if (n < 0) {
            if (errno == EINTR) continue;
            return -1;
        }
        *received += (size_t)n;
    }
    return 0;
}

static void *diameter_tcp_server(void *unused)
{
    int listener;
    struct sockaddr_in address;
    socklen_t address_size = sizeof(address);
    (void)unused;

    listener = socket(AF_INET, SOCK_STREAM, 0);
    if (listener < 0) die("socket");
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    address.sin_port = 0;
    if (bind(listener, (struct sockaddr *)&address, sizeof(address)) < 0)
        die("bind");
    if (listen(listener, 16) < 0) die("listen");
    if (getsockname(listener, (struct sockaddr *)&address, &address_size) < 0)
        die("getsockname");
    atomic_store_explicit(&server_port, ntohs(address.sin_port), memory_order_release);

    for (;;) {
        int client = accept(listener, NULL, NULL);
        uint8_t frame[65535];
        uint32_t response;
        size_t received;
        int result;
        if (client < 0) {
            if (errno == EINTR) continue;
            die("accept");
        }
        atomic_fetch_add_explicit(&accepted_connections, 1, memory_order_relaxed);
        if (read_all(client, frame, sizeof(frame), &received) < 0) {
            close(client);
            continue;
        }
        result = open5gs_diam_parse_one(frame, received);
        atomic_fetch_add_explicit(&parsed_frames, 1, memory_order_relaxed);
        if (result < 0)
            atomic_fetch_add_explicit(&framing_rejected, 1, memory_order_relaxed);
        else if (result == 0)
            atomic_fetch_add_explicit(&dictionary_accepted, 1, memory_order_relaxed);
        else
            atomic_fetch_add_explicit(&dictionary_rejected, 1, memory_order_relaxed);
        response = htonl((uint32_t)(result + 1));
        (void)send(client, &response, sizeof(response), MSG_NOSIGNAL);
        close(client);
    }
    return NULL;
}

static void report_tcp_activity(void)
{
    fprintf(stderr,
            "TCP_INGRESS accepted=%llu parsed=%llu framing_rejected=%llu "
            "dictionary_accepted=%llu dictionary_rejected=%llu\n",
            (unsigned long long)atomic_load(&accepted_connections),
            (unsigned long long)atomic_load(&parsed_frames),
            (unsigned long long)atomic_load(&framing_rejected),
            (unsigned long long)atomic_load(&dictionary_accepted),
            (unsigned long long)atomic_load(&dictionary_rejected));
}

int LLVMFuzzerInitialize(int *argc, char ***argv)
{
    pthread_t server;
    const struct timespec startup_delay = { .tv_sec = 0, .tv_nsec = 1000000 };
    int result = open5gs_diam_parser_initialize(argc, argv);
    if (result != 0) return result;
    if (pthread_create(&server, NULL, diameter_tcp_server, NULL) != 0) {
        fprintf(stderr, "failed to start loopback Diameter TCP parser\n");
        abort();
    }
    while (atomic_load_explicit(&server_port, memory_order_acquire) == 0)
        nanosleep(&startup_delay, NULL);
    if (atexit(report_tcp_activity) != 0) {
        fprintf(stderr, "failed to register TCP activity report\n");
        abort();
    }
    fprintf(stderr, "TCP_INGRESS listening=127.0.0.1:%u\n",
            (unsigned int)atomic_load(&server_port));
    return 0;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    struct sockaddr_in address;
    uint32_t response;
    size_t sent = 0;
    size_t received = 0;
    int fd;

    if (size > 65535) return 0;
    fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) die("client socket");
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    address.sin_port = htons(atomic_load_explicit(&server_port, memory_order_acquire));
    while (connect(fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        if (errno == EINTR) continue;
        die("client connect");
    }
    while (sent < size) {
        ssize_t n = send(fd, data + sent, size - sent, MSG_NOSIGNAL);
        if (n < 0) {
            if (errno == EINTR) continue;
            die("client send");
        }
        sent += (size_t)n;
    }
    if (shutdown(fd, SHUT_WR) < 0) die("client shutdown");
    if (read_all(fd, (uint8_t *)&response, sizeof(response), &received) < 0 ||
            received != sizeof(response))
        die("client response");
    close(fd);
    {
        uint64_t transaction = atomic_fetch_add_explicit(
                &client_transactions, 1, memory_order_relaxed) + 1;
        if (transaction <= 8)
            fprintf(stderr,
                    "TCP_INGRESS delivered=%llu bytes=%zu parser_result=%d\n",
                    (unsigned long long)transaction, size,
                    (int)ntohl(response) - 1);
    }
    return 0;
}

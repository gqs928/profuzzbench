#define _POSIX_C_SOURCE 200809L
#include <arpa/inet.h>
#include <errno.h>
#include <netinet/in.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
#include <wolfssl/options.h>
#include <wolfssl/ssl.h>

static volatile sig_atomic_t running = 1;
static void stop_server(int sig) { (void)sig; running = 0; }

int main(int argc, char **argv)
{
    struct sockaddr_in address;
    struct sigaction action;
    WOLFSSL_CTX *ctx;
    unsigned long connections = 0, completed = 0, rejected = 0;
    int listener, port, reuse = 1;
    if (argc != 4) { fprintf(stderr, "usage: %s CERT KEY PORT\n", argv[0]); return 2; }
    port = atoi(argv[3]);
    if (port < 1 || port > 65535) { fprintf(stderr, "invalid port\n"); return 2; }
    memset(&action, 0, sizeof(action)); action.sa_handler = stop_server;
    sigemptyset(&action.sa_mask); sigaction(SIGINT, &action, NULL); sigaction(SIGTERM, &action, NULL);
    signal(SIGPIPE, SIG_IGN);
    if (wolfSSL_Init() != WOLFSSL_SUCCESS) return 1;
    ctx = wolfSSL_CTX_new(wolfTLSv1_2_server_method());
    if (ctx == NULL ||
        wolfSSL_CTX_use_certificate_file(ctx, argv[1], SSL_FILETYPE_PEM) != WOLFSSL_SUCCESS ||
        wolfSSL_CTX_use_PrivateKey_file(ctx, argv[2], SSL_FILETYPE_PEM) != WOLFSSL_SUCCESS) {
        fprintf(stderr, "wolfSSL context/certificate setup failed\n");
        wolfSSL_CTX_free(ctx); wolfSSL_Cleanup(); return 1;
    }
    listener = socket(AF_INET, SOCK_STREAM, 0);
    if (listener < 0) { perror("socket"); wolfSSL_CTX_free(ctx); wolfSSL_Cleanup(); return 1; }
    setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));
    memset(&address, 0, sizeof(address)); address.sin_family = AF_INET;
    address.sin_port = htons((unsigned short)port); address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (bind(listener, (struct sockaddr *)&address, sizeof(address)) < 0 || listen(listener, 64) < 0) {
        perror("bind/listen loopback"); close(listener); wolfSSL_CTX_free(ctx); wolfSSL_Cleanup(); return 1;
    }
    printf("READY 127.0.0.1:%d wolfSSL 5.9.4 TLS1.2\n", port); fflush(stdout);
    while (running) {
        struct timeval timeout = {.tv_sec = 0, .tv_usec = 250000};
        int client = accept(listener, NULL, NULL);
        WOLFSSL *ssl;
        if (client < 0) { if (errno == EINTR) continue; perror("accept"); break; }
        setsockopt(client, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
        setsockopt(client, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
        connections++; ssl = wolfSSL_new(ctx);
        if (ssl != NULL && wolfSSL_set_fd(ssl, client) == WOLFSSL_SUCCESS && wolfSSL_accept(ssl) == WOLFSSL_SUCCESS) completed++;
        else rejected++;
        wolfSSL_free(ssl); close(client);
        if (connections % 1000 == 0) { printf("PROGRESS connections=%lu handshakes=%lu rejected=%lu\n", connections, completed, rejected); fflush(stdout); }
    }
    printf("FINAL connections=%lu handshakes=%lu rejected=%lu\n", connections, completed, rejected);
    close(listener); wolfSSL_CTX_free(ctx); wolfSSL_Cleanup(); return 0;
}

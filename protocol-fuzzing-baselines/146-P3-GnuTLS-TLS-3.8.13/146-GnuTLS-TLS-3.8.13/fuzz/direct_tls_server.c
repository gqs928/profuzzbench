#define _POSIX_C_SOURCE 200809L
#include <arpa/inet.h>
#include <errno.h>
#include <gnutls/gnutls.h>
#include <netinet/in.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

static volatile sig_atomic_t running = 1;
static void stop_server(int sig) { (void)sig; running = 0; }

int main(int argc, char **argv)
{
    struct sockaddr_in address;
    struct sigaction action;
    gnutls_certificate_credentials_t credentials = NULL;
    unsigned long connections = 0, completed = 0, rejected = 0;
    int listener, port, reuse = 1;
    if (argc != 4) { fprintf(stderr, "usage: %s CERT KEY PORT\n", argv[0]); return 2; }
    port = atoi(argv[3]);
    if (port < 1 || port > 65535) { fprintf(stderr, "invalid port\n"); return 2; }
    memset(&action, 0, sizeof(action)); action.sa_handler = stop_server;
    sigemptyset(&action.sa_mask); sigaction(SIGINT, &action, NULL); sigaction(SIGTERM, &action, NULL);
    signal(SIGPIPE, SIG_IGN);
    if (gnutls_global_init() < 0 || gnutls_certificate_allocate_credentials(&credentials) < 0 ||
        gnutls_certificate_set_x509_key_file(credentials, argv[1], argv[2], GNUTLS_X509_FMT_PEM) < 0) {
        fprintf(stderr, "GnuTLS certificate setup failed\n");
        if (credentials) gnutls_certificate_free_credentials(credentials);
        gnutls_global_deinit(); return 1;
    }
    listener = socket(AF_INET, SOCK_STREAM, 0);
    if (listener < 0) { perror("socket"); gnutls_certificate_free_credentials(credentials); gnutls_global_deinit(); return 1; }
    setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));
    memset(&address, 0, sizeof(address)); address.sin_family = AF_INET;
    address.sin_port = htons((unsigned short)port); address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (bind(listener, (struct sockaddr *)&address, sizeof(address)) < 0 || listen(listener, 64) < 0) {
        perror("bind/listen loopback"); close(listener); gnutls_certificate_free_credentials(credentials); gnutls_global_deinit(); return 1;
    }
    printf("READY 127.0.0.1:%d GnuTLS 3.8.13 TLS1.3\n", port); fflush(stdout);
    while (running) {
        struct timeval timeout = {.tv_sec = 0, .tv_usec = 250000};
        int client = accept(listener, NULL, NULL), rc;
        gnutls_session_t session;
        if (client < 0) { if (errno == EINTR) continue; perror("accept"); break; }
        setsockopt(client, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
        setsockopt(client, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
        connections++;
        rc = gnutls_init(&session, GNUTLS_SERVER);
        if (rc >= 0) {
            rc = gnutls_priority_set_direct(session, "NORMAL:-VERS-ALL:+VERS-TLS1.3", NULL);
            if (rc >= 0) rc = gnutls_credentials_set(session, GNUTLS_CRD_CERTIFICATE, credentials);
            if (rc >= 0) { gnutls_transport_set_int(session, client); rc = gnutls_handshake(session); }
            if (rc >= 0) completed++; else rejected++;
            gnutls_deinit(session);
        } else rejected++;
        close(client);
        if (connections % 1000 == 0) { printf("PROGRESS connections=%lu handshakes=%lu rejected=%lu\n", connections, completed, rejected); fflush(stdout); }
    }
    printf("FINAL connections=%lu handshakes=%lu rejected=%lu\n", connections, completed, rejected);
    close(listener); gnutls_certificate_free_credentials(credentials); gnutls_global_deinit(); return 0;
}

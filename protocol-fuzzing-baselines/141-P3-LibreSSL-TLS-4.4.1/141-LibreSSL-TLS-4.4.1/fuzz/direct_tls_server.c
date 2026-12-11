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

#include <openssl/err.h>
#include <openssl/ssl.h>

static volatile sig_atomic_t running = 1;

static void stop_server(int sig)
{
	(void)sig;
	running = 0;
}

int main(int argc, char **argv)
{
	SSL_CTX *ctx = NULL;
	struct sockaddr_in address;
	struct sigaction action;
	unsigned long connections = 0, completed = 0, rejected = 0;
	int listener = -1, port;

	if (argc != 4) {
		fprintf(stderr, "usage: %s CERT KEY PORT\n", argv[0]);
		return 2;
	}
	port = atoi(argv[3]);
	if (port < 1 || port > 65535) {
		fprintf(stderr, "invalid port\n");
		return 2;
	}
	memset(&action, 0, sizeof(action));
	action.sa_handler = stop_server;
	sigemptyset(&action.sa_mask);
	sigaction(SIGINT, &action, NULL);
	sigaction(SIGTERM, &action, NULL);

	ctx = SSL_CTX_new(TLS_server_method());
	if (ctx == NULL ||
	    SSL_CTX_set_min_proto_version(ctx, TLS1_2_VERSION) != 1 ||
	    SSL_CTX_set_max_proto_version(ctx, TLS1_2_VERSION) != 1 ||
	    SSL_CTX_use_certificate_chain_file(ctx, argv[1]) != 1 ||
	    SSL_CTX_use_PrivateKey_file(ctx, argv[2], SSL_FILETYPE_PEM) != 1 ||
	    SSL_CTX_check_private_key(ctx) != 1) {
		ERR_print_errors_fp(stderr);
		SSL_CTX_free(ctx);
		return 1;
	}

	listener = socket(AF_INET, SOCK_STREAM, 0);
	if (listener < 0) {
		perror("socket");
		SSL_CTX_free(ctx);
		return 1;
	}
	int reuse = 1;
	setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));
	memset(&address, 0, sizeof(address));
	address.sin_family = AF_INET;
	address.sin_port = htons((unsigned short)port);
	address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	if (bind(listener, (struct sockaddr *)&address, sizeof(address)) < 0 ||
	    listen(listener, 64) < 0) {
		perror("bind/listen loopback");
		close(listener);
		SSL_CTX_free(ctx);
		return 1;
	}
	printf("READY 127.0.0.1:%d LibreSSL %s TLS1.2\n", port, LIBRESSL_VERSION_TEXT);
	fflush(stdout);

	while (running) {
		struct timeval timeout = { .tv_sec = 0, .tv_usec = 250000 };
		SSL *ssl;
		int client = accept(listener, NULL, NULL);
		if (client < 0) {
			if (errno == EINTR)
				continue;
			perror("accept");
			break;
		}
		setsockopt(client, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
		setsockopt(client, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
		connections++;
		ssl = SSL_new(ctx);
		if (ssl != NULL && SSL_set_fd(ssl, client) == 1) {
			SSL_set_accept_state(ssl);
			if (SSL_accept(ssl) == 1)
				completed++;
			else
				rejected++;
		}	else {
			rejected++;
		}
		SSL_free(ssl);
		close(client);
		if ((connections % 1000) == 0) {
			printf("PROGRESS connections=%lu handshakes=%lu rejected=%lu\n",
			       connections, completed, rejected);
			fflush(stdout);
		}
	}
	printf("FINAL connections=%lu handshakes=%lu rejected=%lu\n",
	       connections, completed, rejected);
	close(listener);
	SSL_CTX_free(ctx);
	return 0;
}

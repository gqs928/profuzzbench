#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdio.h>
#include <errno.h>

#include "initiator.h"
#include "iscsi_proto.h"

static unsigned long long tcp_sessions;
static unsigned long long peer_bytes;
static unsigned long long parser_calls;
static unsigned long long parsed_pdus;

static void report_counters(void)
{
	fprintf(stderr,
		"OPEN_ISCSI_TCP_FUZZ sessions=%llu peer_bytes=%llu parser_calls=%llu parsed_pdus=%llu\n",
		tcp_sessions, peer_bytes, parser_calls, parsed_pdus);
}

static int make_loopback_tcp_pair(int *client_fd, int *peer_fd)
{
	int listener = -1;
	struct sockaddr_in address;
	socklen_t address_len = sizeof(address);
	int yes = 1;
	int result = -1;

	listener = socket(AF_INET, SOCK_STREAM, 0);
	if (listener < 0)
		goto done;
	setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));
	memset(&address, 0, sizeof(address));
	address.sin_family = AF_INET;
	address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	address.sin_port = 0;
	if (bind(listener, (struct sockaddr *)&address, sizeof(address)) < 0 ||
	    listen(listener, 1) < 0 ||
	    getsockname(listener, (struct sockaddr *)&address, &address_len) < 0)
		goto done;

	*peer_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (*peer_fd < 0)
		goto done;
	if (connect(*peer_fd, (struct sockaddr *)&address, sizeof(address)) < 0)
		goto done;
	*client_fd = accept(listener, NULL, NULL);
	if (*client_fd < 0)
		goto done;
	result = 0;
done:
	if (listener >= 0)
		close(listener);
	if (result < 0) {
		if (*peer_fd >= 0)
			close(*peer_fd);
		if (*client_fd >= 0)
			close(*client_fd);
	}
	return result;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	iscsi_session_t *session;
	struct iscsi_hdr hdr;
	int client_fd = -1;
	int peer_fd = -1;
	int parsed;
	size_t sent = 0;

	if (size < sizeof(struct iscsi_hdr) || size > 8192)
		return 0;
	if (make_loopback_tcp_pair(&client_fd, &peer_fd) < 0)
		return 0;
	while (sent < size) {
		ssize_t n = send(peer_fd, data + sent, size - sent, MSG_NOSIGNAL);
		if (n <= 0)
			break;
		sent += (size_t)n;
	}
	peer_bytes += sent;
	shutdown(peer_fd, SHUT_WR);
	close(peer_fd);
	peer_fd = -1;
	if (sent != size) {
		close(client_fd);
		return 0;
	}

	session = calloc(1, sizeof(*session));
	if (!session) {
		close(client_fd);
		return 0;
	}
	session->conn[0].session = session;
	session->conn[0].socket_fd = client_fd;
	tcp_sessions++;
	parser_calls++;
	parsed = iscsi_io_recv_pdu(&session->conn[0], &hdr, ISCSI_DIGEST_NONE,
				   session->conn[0].data,
				   sizeof(session->conn[0].data),
				   ISCSI_DIGEST_NONE, 1);
	if (parsed > 0)
		parsed_pdus++;
	close(client_fd);
	free(session);
	return 0;
}

__attribute__((constructor)) static void register_counter_report(void)
{
	atexit(report_counters);
}

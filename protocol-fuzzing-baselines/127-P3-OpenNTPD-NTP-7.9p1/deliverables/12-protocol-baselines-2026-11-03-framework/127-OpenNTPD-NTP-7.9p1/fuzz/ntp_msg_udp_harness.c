/*
 * Drive OpenNTPD 7.9p1's original ntp_getmsg() through the same local UDP
 * receive shape used by server_dispatch(): char buf[NTP_MSGSIZE], recvfrom,
 * then ntp_getmsg().
 */
#define _DEFAULT_SOURCE
#include <arpa/inet.h>
#include <errno.h>
#include <netinet/in.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#include "ntpd.h"
#include "ntp_msg_udp_harness.h"

#define MAX_UDP_PAYLOAD 65507U

static int client_fd = -1;
static int target_fd = -1;
static unsigned long long udp_frames;
static unsigned long long accepted;
static unsigned long long rejected;
static unsigned long long truncated;
static unsigned long long outside;
static unsigned long long infrastructure_errors;

void log_debug(const char *fmt, ...) { (void)fmt; }
void log_warn(const char *fmt, ...) { (void)fmt; }
void log_warnx(const char *fmt, ...) { (void)fmt; }
const char *log_sockaddr(struct sockaddr *sa) { (void)sa; return "fuzz-peer"; }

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
openntpd_udp_parse_one(const uint8_t *data, size_t size)
{
	struct sockaddr_storage peer;
	socklen_t peer_len = sizeof(peer);
	struct ntp_msg msg;
	uint8_t buf[NTP_MSGSIZE];
	uint32_t response, client_response;
	ssize_t received;
	int result;

	if (size > MAX_UDP_PAYLOAD) {
		outside++;
		return OPENNTPD_UDP_OUTSIDE;
	}
	if ((client_fd < 0 && udp_pair_init() != 0) ||
	    send(client_fd, data, size, 0) != (ssize_t)size) {
		infrastructure_errors++;
		return OPENNTPD_UDP_INFRA_ERROR;
	}
	memset(&peer, 0, sizeof(peer));
	received = recvfrom(target_fd, buf, sizeof(buf), 0,
	    (struct sockaddr *)&peer, &peer_len);
	if (received < 0) {
		infrastructure_errors++;
		return OPENNTPD_UDP_INFRA_ERROR;
	}
	udp_frames++;
	if ((size_t)received < size)
		truncated++;
	memset(&msg, 0, sizeof(msg));
	result = ntp_getmsg((struct sockaddr *)&peer, (char *)buf, received, &msg) == 0 ?
	    OPENNTPD_UDP_ACCEPTED : OPENNTPD_UDP_REJECTED;
	if (result == OPENNTPD_UDP_ACCEPTED)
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
		return OPENNTPD_UDP_INFRA_ERROR;
	}
	return result;
}

__attribute__((destructor)) static void
report_and_close_udp_pair(void)
{
	fprintf(stderr,
	    "UDP_INGRESS frames=%llu accepted=%llu rejected=%llu truncated=%llu outside=%llu infrastructure_errors=%llu\n",
	    udp_frames, accepted, rejected, truncated, outside, infrastructure_errors);
	if (client_fd >= 0)
		close(client_fd);
	if (target_fd >= 0)
		close(target_fd);
}

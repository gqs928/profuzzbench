/*
 * Exercise the original OpenNTPD 7.9p1 ntp_getmsg() parser entry.
 * The implementation is compiled from src/ntp_msg.c; only logging side
 * effects are stubbed so the parser remains the exact upstream function.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ntpd.h"

enum input_result {
	INPUT_REJECTED = 0,
	INPUT_ACCEPTED = 1,
	INPUT_OUTSIDE_DATAGRAM = 2
};

/* OpenNTPD's NTP datagram receive path uses a 68-byte buffer.  This harness
 * directly targets ntp_getmsg(), so it keeps a UDP-sized ceiling to bound
 * work and marks larger inputs outside the modeled datagram domain. */
#define MAX_UDP_PAYLOAD 65507U

void
log_debug(const char *fmt, ...)
{
	(void)fmt;
}

void
log_warn(const char *fmt, ...)
{
	(void)fmt;
}

void
log_warnx(const char *fmt, ...)
{
	(void)fmt;
}

const char *
log_sockaddr(struct sockaddr *sa)
{
	(void)sa;
	return "fuzz-peer";
}

static int
openntpd_parse_one(const uint8_t *data, size_t size)
{
	struct sockaddr_storage peer;
	struct ntp_msg msg;

	if (size > MAX_UDP_PAYLOAD)
		return INPUT_OUTSIDE_DATAGRAM;
	memset(&peer, 0, sizeof(peer));
	memset(&msg, 0, sizeof(msg));
	return ntp_getmsg((struct sockaddr *)&peer, (char *)data,
	    (ssize_t)size, &msg) == 0 ? INPUT_ACCEPTED : INPUT_REJECTED;
}

#ifndef OPENNTPD_REPLAY
int
LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	(void)openntpd_parse_one(data, size);
	return 0;
}
#else
int
main(int argc, char **argv)
{
	unsigned long accepted = 0, rejected = 0, outside = 0;
	int failed = 0;

	if (argc < 2) {
		fprintf(stderr, "usage: %s FILE...\n", argv[0]);
		return 2;
	}
	for (int i = 1; i < argc; i++) {
		uint8_t data[MAX_UDP_PAYLOAD + 1];
		FILE *in = fopen(argv[i], "rb");
		size_t size;
		int result;

		if (in == NULL) {
			perror(argv[i]);
			failed = 1;
			continue;
		}
		size = fread(data, 1, sizeof(data), in);
		if (ferror(in)) {
			perror(argv[i]);
			failed = 1;
			fclose(in);
			continue;
		}
		if (fclose(in) != 0) {
			perror(argv[i]);
			failed = 1;
			continue;
		}
		result = openntpd_parse_one(data, size);
		if (result == INPUT_ACCEPTED) {
			accepted++;
			printf("%s\t%zu\tACCEPT\n", argv[i], size);
		} else if (result == INPUT_REJECTED) {
			rejected++;
			printf("%s\t%zu\tREJECT\n", argv[i], size);
		} else {
			outside++;
			printf("%s\t%zu\tOUTSIDE_DATAGRAM\n", argv[i], size);
		}
	}
	printf("SUMMARY accepted=%lu rejected=%lu outside=%lu infrastructure_errors=%d\n",
	    accepted, rejected, outside, failed);
	return failed ? 1 : 0;
}
#endif

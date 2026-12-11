#ifndef OPENNTPD_UDP_HARNESS_H
#define OPENNTPD_UDP_HARNESS_H

#include <stddef.h>
#include <stdint.h>

enum openntpd_udp_result {
	OPENNTPD_UDP_REJECTED = 0,
	OPENNTPD_UDP_ACCEPTED = 1,
	OPENNTPD_UDP_OUTSIDE = 2,
	OPENNTPD_UDP_INFRA_ERROR = 3
};

int openntpd_udp_parse_one(const uint8_t *, size_t);

#endif

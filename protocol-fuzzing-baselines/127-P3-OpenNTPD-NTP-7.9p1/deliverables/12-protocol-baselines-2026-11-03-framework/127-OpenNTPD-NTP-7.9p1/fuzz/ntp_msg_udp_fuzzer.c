#include "ntp_msg_udp_harness.h"

int
LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	(void)openntpd_udp_parse_one(data, size);
	return 0;
}

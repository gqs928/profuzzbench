#define _DEFAULT_SOURCE
#include <netinet/ip.h>
#include <stdint.h>
#include <string.h>

#include "ospf.h"
#include "ospf_hdr_sanity_check.c"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	struct ip ip;
	struct ospf_hdr ospf;
	struct area area = {0};
	struct iface iface = {0};
	size_t ip_header_len;
	size_t ospf_len;

	if (size < sizeof(ip))
		return 0;
	memcpy(&ip, data, sizeof(ip));
	ip_header_len = (size_t)ip.ip_hl * 4;
	if (ip_header_len < sizeof(ip) || ip_header_len > size)
		return 0;
	ospf_len = size - ip_header_len;
	if (ospf_len < sizeof(ospf))
		return 0;
	memcpy(&ospf, data + ip_header_len, sizeof(ospf));
	iface.type = (enum iface_type)(data[ip_header_len + 1] % 5);
	iface.area = &area;
	iface.state = data[2];
	(void)ospf_hdr_sanity_check(&ip, &ospf, (u_int16_t)ospf_len, &iface);
	return 0;
}

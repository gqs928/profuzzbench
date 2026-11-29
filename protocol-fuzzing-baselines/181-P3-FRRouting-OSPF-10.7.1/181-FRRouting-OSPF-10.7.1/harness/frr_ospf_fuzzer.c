#include <stdint.h>
#include <string.h>

#include "frr_ospf_defs.h"
#include "frr_ospf_parser.c"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	uint8_t packet[65535];
	if (size > sizeof(packet))
		size = sizeof(packet);
	if (size < OSPF_HEADER_SIZE)
		return 0;
	memcpy(packet, data, size);
	(void)ospf_packet_examin((struct ospf_header *)packet, (unsigned)size);
	return 0;
}

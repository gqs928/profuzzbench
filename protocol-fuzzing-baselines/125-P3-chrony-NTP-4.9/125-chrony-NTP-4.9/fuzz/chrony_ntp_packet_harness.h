#ifndef CHRONY_NTP_PACKET_HARNESS_H
#define CHRONY_NTP_PACKET_HARNESS_H

#include "config.h"
#include "sysincl.h"
#include "ntp.h"

#include <stddef.h>
#include <stdint.h>

/* -1 means outside this harness's bounded input seam; otherwise 0 rejects
 * the packet and 1 means chrony's packet parser accepted its layout. */
int chrony_parse_ntp_packet(const uint8_t *data, size_t size,
                            NTP_PacketInfo *info);

#endif

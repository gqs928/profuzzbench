#ifndef TAC_PLUS_NG_PACKET_HARNESS_H
#define TAC_PLUS_NG_PACKET_HARNESS_H

#include <stddef.h>
#include <stdint.h>

/* -1: frame outside this harness seam; 0: body rejected; 1: body accepted. */
int tacplus_ng_validate_packet(const uint8_t *data, size_t size);

#endif

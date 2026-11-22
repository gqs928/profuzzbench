#ifndef TAC_PLUS_PACKET_HARNESS_H
#define TAC_PLUS_PACKET_HARNESS_H

#include <stddef.h>
#include <stdint.h>

/* 1 = read_packet accepted one TACACS+ frame, 0 = target rejected it, -1 = harness error. */
int tacplus_process_packet(const uint8_t *data, size_t size);

#endif

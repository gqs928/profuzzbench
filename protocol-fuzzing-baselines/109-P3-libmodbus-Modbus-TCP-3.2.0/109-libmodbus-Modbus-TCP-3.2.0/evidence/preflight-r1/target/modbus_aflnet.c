/* AFLNet parser for Modbus/TCP MBAP-framed ADUs. */
#include <stdint.h>
#include <string.h>
#include "alloc-inl.h"
#include "aflnet.h"

#define MODBUS_MBAP_MIN_LENGTH 2U
#define MODBUS_MBAP_MAX_LENGTH 254U

static unsigned int be16(const unsigned char *p) {
  return ((unsigned int)p[0] << 8) | p[1];
}

static int frame_length(const unsigned char *buf, unsigned int size,
                        unsigned int offset, unsigned int *total_ref) {
  unsigned int mbap_length;
  if (size - offset < 6) return -1;
  mbap_length = be16(buf + offset + 4);
  if (mbap_length < MODBUS_MBAP_MIN_LENGTH || mbap_length > MODBUS_MBAP_MAX_LENGTH)
    return -1;
  if (mbap_length > size - offset - 6) return -1;
  *total_ref = 6 + mbap_length;
  return 0;
}

region_t *extract_requests_modbus(unsigned char *buf, unsigned int buf_size,
                                  unsigned int *region_count_ref) {
  region_t *regions = NULL;
  unsigned int count = 0, offset = 0;
  while (offset < buf_size) {
    unsigned int total = 0;
    if (frame_length(buf, buf_size, offset, &total) != 0) {
      total = buf_size - offset; /* Keep malformed/truncated tail fuzzable. */
    }
    if (total == 0) break;
    regions = (region_t *)ck_realloc(regions, (count + 1) * sizeof(region_t));
    regions[count].start_byte = (int)offset;
    regions[count].end_byte = (int)(offset + total - 1);
    regions[count].modifiable = 1;
    regions[count].state_sequence = NULL;
    regions[count].state_count = 0;
    count++;
    offset += total;
  }
  *region_count_ref = count;
  return regions;
}

unsigned int *extract_response_codes_modbus(unsigned char *buf,
                                            unsigned int buf_size,
                                            unsigned int *state_count_ref) {
  unsigned int *states = (unsigned int *)ck_alloc(sizeof(unsigned int));
  unsigned int count = 1, offset = 0;
  states[0] = 0;
  while (offset < buf_size) {
    unsigned int total = 0, length, function, state;
    if (frame_length(buf, buf_size, offset, &total) != 0) {
      states = (unsigned int *)ck_realloc(states, (count + 1) * sizeof(unsigned int));
      states[count++] = 0xffffffffU;
      break;
    }
    length = be16(buf + offset + 4);
    function = buf[offset + 7]; /* MBAP(7 bytes), then function code. */
    if (function & 0x80U) {
      unsigned int exception = length >= 3 ? buf[offset + 8] : 0xffU;
      state = 0x80000000U | ((function & 0x7fU) << 8) | exception;
    } else {
      state = function;
    }
    states = (unsigned int *)ck_realloc(states, (count + 1) * sizeof(unsigned int));
    states[count++] = state;
    offset += total;
  }
  *state_count_ref = count;
  return states;
}

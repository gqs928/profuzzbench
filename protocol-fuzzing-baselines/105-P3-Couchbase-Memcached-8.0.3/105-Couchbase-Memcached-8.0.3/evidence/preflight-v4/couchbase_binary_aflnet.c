/* AFLNet adapter for Couchbase Server's Memcached binary KV protocol. */
#include <stdint.h>
#include <string.h>

#include "alloc-inl.h"
#include "aflnet.h"

#define CB_HEADER_SIZE 24U
#define CB_MAX_FRAME_SIZE (64U * 1024U * 1024U)

static uint16_t cb_be16(const unsigned char *p) {
  return (uint16_t)(((uint16_t)p[0] << 8) | p[1]);
}

static uint32_t cb_be32(const unsigned char *p) {
  return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
         ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

/* Return 1 for a complete frame, 0 for an incomplete or invalid header. */
static int cb_frame_size(const unsigned char *buf, unsigned int size,
                         unsigned int start, unsigned char magic,
                         unsigned int *frame_size) {
  uint32_t body_size;
  uint16_t key_size;
  unsigned int ext_size;
  if (start > size || size - start < CB_HEADER_SIZE || buf[start] != magic)
    return 0;
  key_size = cb_be16(buf + start + 2);
  ext_size = buf[start + 4];
  body_size = cb_be32(buf + start + 8);
  if (body_size > CB_MAX_FRAME_SIZE ||
      (uint32_t)key_size + ext_size > body_size ||
      body_size > size - start - CB_HEADER_SIZE)
    return 0;
  *frame_size = CB_HEADER_SIZE + body_size;
  return 1;
}

region_t *extract_requests_couchbase(unsigned char *buf, unsigned int buf_size,
                                    unsigned int *region_count_ref) {
  region_t *regions = NULL;
  unsigned int count = 0, start = 0;
  while (start < buf_size) {
    unsigned int frame_size, end;
    if (!cb_frame_size(buf, buf_size, start, 0x80, &frame_size))
      frame_size = buf_size - start; /* Preserve malformed/truncated tail. */
    end = start + frame_size;
    regions = (region_t *)ck_realloc(regions, (count + 1U) * sizeof(region_t));
    regions[count].start_byte = (int)start;
    regions[count].end_byte = (int)(end - 1U);
    regions[count].modifiable = 1;
    regions[count].state_sequence = NULL;
    regions[count].state_count = 0;
    count++;
    start = end;
  }
  *region_count_ref = count;
  return regions;
}

unsigned int *extract_response_codes_couchbase(unsigned char *buf,
                                                unsigned int buf_size,
                                                unsigned int *state_count_ref) {
  unsigned int *states, count = 1, cursor = 0;
  states = (unsigned int *)ck_alloc(sizeof(unsigned int));
  states[0] = 0;
  while (cursor < buf_size) {
    unsigned int frame_size;
    uint16_t status;
    unsigned char opcode;
    if (!cb_frame_size(buf, buf_size, cursor, 0x81, &frame_size)) break;
    opcode = buf[cursor + 1];
    status = cb_be16(buf + cursor + 6);
    /* Keep response opcode and status distinct for response-state feedback. */
    states = (unsigned int *)ck_realloc(states, (count + 1U) * sizeof(unsigned int));
    states[count++] = 0x01000000U | ((unsigned int)opcode << 16) | status;
    cursor += frame_size;
  }
  *state_count_ref = count;
  return states;
}

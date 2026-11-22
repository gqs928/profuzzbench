/* AFLNet parser for OPC UA/TCP UACP frames and MSG response type IDs. */
#include <stdint.h>
#include <string.h>
#include "alloc-inl.h"
#include "aflnet.h"

static uint32_t le32(const unsigned char *p) {
  return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
         ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static int frame_length(const unsigned char *buf, unsigned int size,
                        unsigned int offset, unsigned int *total_ref) {
  uint32_t n;
  if (size - offset < 8) return -1;
  n = le32(buf + offset + 4);
  if (n < 8 || n > size - offset) return -1;
  *total_ref = n;
  return 0;
}

region_t *extract_requests_opcua(unsigned char *buf, unsigned int buf_size,
                                 unsigned int *region_count_ref) {
  region_t *regions = NULL;
  unsigned int count = 0, offset = 0;
  while (offset < buf_size) {
    unsigned int total = 0;
    if (frame_length(buf, buf_size, offset, &total) != 0)
      total = buf_size - offset; /* Preserve malformed/truncated tails. */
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

/* Decode the numeric NodeId used as the MSG service response type. */
static uint32_t msg_response_type(const unsigned char *frame, unsigned int size) {
  unsigned int pos = 24;
  unsigned char encoding;
  if (size <= pos) return 0x7fffffffU;
  encoding = frame[pos++];
  if (encoding == 0 && pos < size) return frame[pos];
  if (encoding == 1 && size - pos >= 3)
    return (uint32_t)frame[pos + 1] | ((uint32_t)frame[pos + 2] << 8);
  if (encoding == 2 && size - pos >= 6)
    return le32(frame + pos + 2);
  return 0x7fffffffU;
}

static uint32_t state_for_frame(const unsigned char *frame, unsigned int size) {
  if (size < 8) return 0xffffffffU;
  if (!memcmp(frame, "MSG", 3)) return 0x80000000U | (msg_response_type(frame, size) & 0x7fffffffU);
  return ((uint32_t)frame[0] << 24) | ((uint32_t)frame[1] << 16) |
         ((uint32_t)frame[2] << 8) | (uint32_t)frame[3];
}

unsigned int *extract_response_codes_opcua(unsigned char *buf,
                                           unsigned int buf_size,
                                           unsigned int *state_count_ref) {
  unsigned int *states = (unsigned int *)ck_alloc(sizeof(unsigned int));
  unsigned int count = 1, offset = 0;
  states[0] = 0;
  while (offset < buf_size) {
    unsigned int total = 0;
    if (frame_length(buf, buf_size, offset, &total) != 0) {
      states = (unsigned int *)ck_realloc(states, (count + 1) * sizeof(unsigned int));
      states[count++] = 0xffffffffU;
      break;
    }
    states = (unsigned int *)ck_realloc(states, (count + 1) * sizeof(unsigned int));
    states[count++] = state_for_frame(buf + offset, total);
    offset += total;
  }
  *state_count_ref = count;
  return states;
}

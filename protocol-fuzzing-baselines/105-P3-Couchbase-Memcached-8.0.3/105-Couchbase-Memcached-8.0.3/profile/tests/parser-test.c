#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "types.h"
#include "alloc-inl.h"
#include "aflnet.h"

region_t *extract_requests_couchbase(unsigned char *buf, unsigned int buf_size,
                                    unsigned int *region_count_ref);
unsigned int *extract_response_codes_couchbase(unsigned char *buf,
                                               unsigned int buf_size,
                                               unsigned int *state_count_ref);

static void be16(unsigned char *p, unsigned int v) {
  p[0] = (unsigned char)(v >> 8); p[1] = (unsigned char)v;
}
static void be32(unsigned char *p, unsigned int v) {
  p[0] = (unsigned char)(v >> 24); p[1] = (unsigned char)(v >> 16);
  p[2] = (unsigned char)(v >> 8); p[3] = (unsigned char)v;
}
static unsigned int packet(unsigned char *p, unsigned char magic,
                           unsigned char opcode, unsigned int status,
                           unsigned int ext, unsigned int key,
                           const unsigned char *body, unsigned int body_size) {
  memset(p, 0, 24U + body_size);
  p[0] = magic; p[1] = opcode; be16(p + 2, key); p[4] = (unsigned char)ext;
  be16(p + 6, status); be32(p + 8, body_size);
  if (body_size) memcpy(p + 24, body, body_size);
  return 24U + body_size;
}

int main(void) {
  unsigned char requests[96], responses[96], body[16] = {0};
  unsigned int n = 0, count = 0, response_count = 0;
  region_t *regions;
  unsigned int *states;
  n += packet(requests + n, 0x80, 0x00, 0, 0, 1, (const unsigned char *)"k", 1);
  n += packet(requests + n, 0x80, 0x01, 0, 8, 1, body, 10);
  requests[n++] = 0x80; requests[n++] = 0x00; /* truncated next header */
  regions = extract_requests_couchbase(requests, n, &count);
  assert(count == 3U);
  assert(regions[0].start_byte == 0 && regions[0].end_byte == 24);
  assert(regions[1].start_byte == 25 && regions[1].end_byte == 58);
  assert(regions[2].start_byte == 59 && regions[2].end_byte == 60);
  ck_free(regions);

  n = 0;
  n += packet(responses + n, 0x81, 0x00, 0, 0, 0, (const unsigned char *)"ok", 2);
  n += packet(responses + n, 0x81, 0x01, 5, 0, 0, NULL, 0);
  responses[n++] = 0x00; /* malformed trailing data is not a response state */
  states = extract_response_codes_couchbase(responses, n, &response_count);
  assert(response_count == 3U);
  assert(states[0] == 0U);
  assert(states[1] == 0x01000000U);
  assert(states[2] == 0x01010005U);
  ck_free(states);
  puts("PASS: Couchbase binary packet boundaries and response-state extraction");
  return 0;
}

#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct region {
  int start_byte;
  int end_byte;
  int modifiable;
  unsigned int *state_sequence;
  unsigned int state_count;
} region_t;

#define ck_realloc(ptr, size) realloc((ptr), (size))
#include "bgp_aflnet.inc"

int main(void) {
  unsigned char data[38] = {0};
  unsigned int count = 0;
  region_t *regions;
  for (unsigned int i = 0; i < 16; ++i) data[i] = 0xff;
  data[17] = 19;
  data[18] = 4;
  for (unsigned int i = 19; i < 35; ++i) data[i] = 0xff;
  data[36] = 19;
  data[37] = 4;
  regions = extract_requests_bgp(data, sizeof(data), &count);
  assert(count == 2 && regions[0].end_byte == 18 && regions[1].end_byte == 37);
  free(regions);
  count = 0;
  unsigned int *states = extract_response_codes_bgp(data, sizeof(data), &count);
  assert(count == 3 && states[1] == 0xB10004U && states[2] == 0xB10004U);
  free(states);
  puts("PASS: BGP message sequence framing and response-state adapter");
  return 0;
}

#include <stdio.h>
#include <string.h>
#include "alloc-inl.h"
#include "aflnet.h"

region_t *extract_requests_opcua(unsigned char *, unsigned int, unsigned int *);
unsigned int *extract_response_codes_opcua(unsigned char *, unsigned int, unsigned int *);

int main(void) {
  unsigned char requests[] = {
    'H','E','L','F',8,0,0,0,
    'O','P','N','F',8,0,0,0,
    'M','S','G','F',8,0,0,0,
    'X','Y','Z'
  };
  unsigned char responses[] = {
    'A','C','K','F',8,0,0,0,
    'M','S','G','F',26,0,0,0, 1,0,0,0, 1,0,0,0, 1,0,0,0, 1,0,0,0, 0,77
  };
  unsigned int count = 0, state_count = 0;
  region_t *regions = extract_requests_opcua(requests, sizeof(requests), &count);
  if (count != 4 || regions[0].start_byte != 0 || regions[0].end_byte != 7 ||
      regions[1].start_byte != 8 || regions[1].end_byte != 15 ||
      regions[2].start_byte != 16 || regions[2].end_byte != 23 ||
      regions[3].start_byte != 24 || regions[3].end_byte != 26) {
    fprintf(stderr, "OPC UA parser did not preserve complete frames and malformed tail\n");
    return 1;
  }
  ck_free(regions);
  unsigned int *states = extract_response_codes_opcua(responses, sizeof(responses), &state_count);
  if (state_count != 3 || states[0] != 0 || states[1] != 0x41434b46U ||
      states[2] != 0x8000004dU) {
    fprintf(stderr, "OPC UA response-state decoder mismatch: count=%u ack=%08x msg=%08x\n",
            state_count, states[1], states[2]);
    return 2;
  }
  ck_free(states);
  puts("PASS: UACP lengths split HEL/OPN/MSG, malformed tails stay fuzzable, and response states include MSG service type IDs.");
  return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "alloc-inl.h"
#include "aflnet.h"

int main(void) {
  unsigned char req[] = {
    0x00,0x01,0x00,0x00,0x00,0x06,0x01,0x03,0x00,0x00,0x00,0x02,
    0x00,0x02,0x00,0x00,0x00,0x06,0x01,0x06,0x00,0x00,0x12,0x34
  };
  unsigned char resp[] = {
    0x00,0x01,0x00,0x00,0x00,0x07,0x01,0x03,0x04,0x00,0x01,0x00,0x02,
    0x00,0x02,0x00,0x00,0x00,0x03,0x01,0x83,0x02
  };
  unsigned char truncated[] = {0x00,0x03,0x00,0x00,0x00,0x08,0x01,0x03,0x00};
  unsigned char empty_input[1] = {0};
  unsigned int regions_n = 0, states_n = 0, truncated_n = 0, empty_n = 1;
  region_t *regions = extract_requests_modbus(req, sizeof(req), &regions_n);
  unsigned int *states = extract_response_codes_modbus(resp, sizeof(resp), &states_n);
  region_t *tail = extract_requests_modbus(truncated, sizeof(truncated), &truncated_n);
  region_t *empty = extract_requests_modbus(empty_input, 0, &empty_n);
  if (regions_n != 2 || regions[0].start_byte != 0 || regions[0].end_byte != 11 ||
      regions[1].start_byte != 12 || regions[1].end_byte != 23) {
    fprintf(stderr, "Modbus request framing failed: regions=%u\n", regions_n); return 1;
  }
  if (states_n != 3 || states[0] != 0 || states[1] != 3 || states[2] != 0x80000302U) {
    fprintf(stderr, "Modbus response state parsing failed: states=%u\n", states_n); return 1;
  }
  if (truncated_n != 1 || tail[0].start_byte != 0 || tail[0].end_byte != 8) {
    fprintf(stderr, "Modbus truncated-tail preservation failed: regions=%u\n", truncated_n); return 1;
  }
  if (empty_n != 0 || empty != NULL) {
    fprintf(stderr, "Modbus empty input should return no request regions: regions=%u\n", empty_n); return 1;
  }
  ck_free(regions); ck_free(states); ck_free(tail); ck_free(empty);
  puts("PASS: MBAP lengths split complete ADUs, malformed tails remain fuzzable, empty input returns no regions, and response states distinguish function and exception codes.");
  return 0;
}

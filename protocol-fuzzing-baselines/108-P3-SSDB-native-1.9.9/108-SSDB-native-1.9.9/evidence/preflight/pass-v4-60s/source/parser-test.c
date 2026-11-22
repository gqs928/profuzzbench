#include <stdio.h>
#include <string.h>
#include "alloc-inl.h"
#include "aflnet.h"

int main(void)
{
  /* A four-byte value includes LF and must not create a false packet boundary. */
  unsigned char request[] = "3\nset\n1\nk\n4\nx\nyz\n\n3\nget\n1\nk\n\n";
  unsigned char response[] = "2\nok\n3\nval\n4\nx\nyz\n\n";
  unsigned int region_count = 0, state_count = 0;
  unsigned char blank_line[] = "\n";
  region_t *regions = extract_requests_ssdb(request, sizeof(request) - 1, &region_count);
  unsigned int *states = extract_response_codes_ssdb(response, sizeof(response) - 1, &state_count);
  if (region_count != 2 || regions[0].start_byte != 0 || regions[1].start_byte <= regions[0].end_byte) {
    fprintf(stderr, "SSDB request framing failed (regions=%u)\n", region_count);
    return 1;
  }
  ck_free(regions);
  regions = extract_requests_ssdb(blank_line, sizeof(blank_line) - 1, &region_count);
  if (region_count != 0 || regions != NULL) {
    fprintf(stderr, "SSDB blank-line input should have no request regions (regions=%u)\n", region_count);
    return 1;
  }
  ck_free(regions);
  regions = extract_requests_ssdb(blank_line, 0, &region_count);
  if (region_count != 0 || regions != NULL) {
    fprintf(stderr, "SSDB empty input should have no request regions (regions=%u)\n", region_count);
    return 1;
  }
  ck_free(regions);
  regions = extract_requests_ssdb(request, sizeof(request) - 1, &region_count);
  if (state_count != 4 || states[0] != 0 || states[1] != 1 || states[2] != 21 || states[3] != 22) {
    fprintf(stderr, "SSDB response framing/state failed (states=%u)\n", state_count);
    return 1;
  }
  ck_free(states);
  ck_free(regions);
  puts("PASS: SSDB length-prefixed blocks preserve embedded LF; empty/blank inputs return no request regions safely.");
  return 0;
}

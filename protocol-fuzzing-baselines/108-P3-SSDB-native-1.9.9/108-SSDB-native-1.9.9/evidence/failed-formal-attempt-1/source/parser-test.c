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
  region_t *regions = extract_requests_ssdb(request, sizeof(request) - 1, &region_count);
  unsigned int *states = extract_response_codes_ssdb(response, sizeof(response) - 1, &state_count);
  if (region_count != 2 || regions[0].start_byte != 0 || regions[1].start_byte <= regions[0].end_byte) {
    fprintf(stderr, "SSDB request framing failed (regions=%u)\n", region_count);
    return 1;
  }
  if (state_count != 4 || states[0] != 0 || states[1] != 1 || states[2] != 21 || states[3] != 22) {
    fprintf(stderr, "SSDB response framing/state failed (states=%u)\n", state_count);
    return 1;
  }
  ck_free(regions);
  ck_free(states);
  puts("PASS: SSDB length-prefixed blocks preserve embedded LF and blank-line packet boundaries.");
  return 0;
}

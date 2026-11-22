#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "types.h"
#include "aflnet.h"

int main(void) {
  unsigned char input[] = {255,251,1,'u','s','e','r','\r','\n',255,250,24,1,255,240,255};
  unsigned int n = 0, i;
  region_t *regions = extract_requests_telnet(input, sizeof(input), &n);
  assert(n == 4);
  assert(regions[0].start_byte == 0 && regions[0].end_byte == 2);
  assert(regions[1].start_byte == 3 && regions[1].end_byte == 8);
  assert(regions[2].start_byte == 9 && regions[2].end_byte == 14);
  assert(regions[3].start_byte == 15 && regions[3].end_byte == 15);

  {
    unsigned char response[] = {255,253,1,'l','o','g','i','n',':',' ',255,250,24,0,'x',255,240};
    unsigned int *states = extract_response_codes_telnet(response, sizeof(response), &n);
    int have_option = 0, have_text = 0, have_subnegotiation = 0;
    assert(n >= 4);
    for (i = 0; i < n; i++) {
      if (states[i] == (0x10000000U | (253U << 8) | 1U)) have_option = 1;
      if (states[i] == (0x30000000U | 'l')) have_text = 1;
      if (states[i] == (0x20000000U | 24U)) have_subnegotiation = 1;
    }
    assert(have_option && have_text && have_subnegotiation);
  }

  {
    /* A truncated final IAC must become a state and consume one byte. */
    unsigned char trailing_iac[] = {255};
    unsigned int *states = extract_response_codes_telnet(trailing_iac, sizeof(trailing_iac), &n);
    assert(n == 2);
    assert(states[0] == 0);
    assert(states[1] == (0x18000000U | 255U));
  }
  puts("TELNET parser unit checks passed");
  return 0;
}

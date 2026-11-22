#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned char u8;
typedef unsigned int u32;
#include "alloc-inl.h"
#include "aflnet.h"

int main(void) {
  unsigned int count = 0;
  unsigned char inform[244] = {0};
  inform[0] = 1; /* BOOTREQUEST */
  inform[1] = 1; /* Ethernet */
  inform[2] = 6;
  inform[236] = 99; inform[237] = 130; inform[238] = 83; inform[239] = 99;
  inform[240] = 53; inform[241] = 1; inform[242] = 8; inform[243] = 255;
  unsigned int *states = extract_response_codes_dhcp(inform, sizeof(inform), &count);
  assert(count == 2);
  assert(states[0] == 0);
  assert(states[1] == (0xD0000000U | (1U << 16) | 8U));
  ck_free(states);

  unsigned char no_cookie[239] = {0};
  states = extract_response_codes_dhcp(no_cookie, sizeof(no_cookie), &count);
  assert(count == 2);
  assert(states[1] == (0x0F000000U | (sizeof(no_cookie) & 0xFFFFU)));
  ck_free(states);

  unsigned char truncated[243];
  memcpy(truncated, inform, sizeof(truncated));
  truncated[241] = 4; /* Declared option length exceeds remaining bytes. */
  states = extract_response_codes_dhcp(truncated, sizeof(truncated), &count);
  assert(count == 2);
  assert(states[1] == (0x0F000000U | (sizeof(truncated) & 0xFFFFU)));
  ck_free(states);
  puts("DHCP response-state extraction checks passed");
  return 0;
}

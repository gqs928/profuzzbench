#include <assert.h>
#include <stdio.h>
#include "types.h"
#include "aflnet.h"

int main(void) {
  unsigned char rrq[] = {0,1,'f',0,'o','c','t','e','t',0};
  unsigned int n = 0;
  region_t *regions = extract_requests_tftp(rrq, sizeof(rrq), &n);
  assert(n == 1);
  assert(regions[0].start_byte == 0 && regions[0].end_byte == (int)sizeof(rrq) - 1);

  {
    unsigned char error[] = {0,5,0,1,'n','o','t',' ','f','o','u','n','d',0};
    unsigned int *states = extract_response_codes_tftp(error, sizeof(error), &n);
    assert(n == 2);
    assert(states[0] == 0);
    assert(states[1] == (0x20000000U | 1U));
  }

  {
    unsigned char truncated_opcode[] = {0};
    unsigned int *states = extract_response_codes_tftp(truncated_opcode, sizeof(truncated_opcode), &n);
    assert(n == 2);
    assert(states[1] == (0x0F000000U | 1U));
  }

  {
    unsigned char empty[] = {0};
    unsigned int *states = extract_response_codes_tftp(empty, 0, &n);
    assert(n == 2);
    assert(states[1] == (0x0F000000U | 0U));
  }

  {
    unsigned char empty_request[] = {0};
    regions = extract_requests_tftp(empty_request, 0, &n);
    assert(regions == NULL);
    assert(n == 0);
  }
  puts("TFTP request/response state parser checks passed");
  return 0;
}

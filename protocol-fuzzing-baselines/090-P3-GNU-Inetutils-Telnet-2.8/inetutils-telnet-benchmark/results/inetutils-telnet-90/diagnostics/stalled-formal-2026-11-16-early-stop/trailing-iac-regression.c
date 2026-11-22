#include <stdio.h>
#include <stdlib.h>
#include "types.h"
#include "aflnet.h"
int main(void) { unsigned char b[] = {255}; unsigned int n = 0; unsigned int *s = extract_response_codes_telnet(b, sizeof(b), &n); printf("states=%u\\n", n); free(s); return 0; }

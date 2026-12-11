#include "ntpsec_udp_harness.h"

int
LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    (void)ntpsec_udp_parse_one(data, size);
    return 0;
}

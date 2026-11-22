#include "tac_plus_packet_harness.h"
#include <stddef.h>

int LLVMFuzzerTestOneInput(const unsigned char *data, size_t size)
{
    (void)tacplus_process_packet(data, (size_t)size);
    return 0;
}

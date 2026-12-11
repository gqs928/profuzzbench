#include "chrony_ntp_packet_harness.h"

#include <string.h>

extern size_t LLVMFuzzerMutate(uint8_t *data, size_t size, size_t max_size);

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    NTP_PacketInfo info;
    (void)chrony_parse_ntp_packet(data, size, &info);
    return 0;
}

size_t LLVMFuzzerCustomMutator(uint8_t *data, size_t size, size_t max_size,
                               unsigned int seed)
{
    size_t mutated;

    (void)seed;
    if (max_size < (size_t)NTP_HEADER_LENGTH)
        return 0;

    mutated = LLVMFuzzerMutate(data, size, max_size);
    if (mutated < (size_t)NTP_HEADER_LENGTH) {
        memset(data, 0, (size_t)NTP_HEADER_LENGTH);
        mutated = (size_t)NTP_HEADER_LENGTH;
    }
    if (mutated > max_size)
        mutated = max_size;
    mutated &= ~(size_t)3;
    if (mutated < (size_t)NTP_HEADER_LENGTH)
        mutated = (size_t)NTP_HEADER_LENGTH;

    /* Preserve only the supported packet version and the NTP four-byte
     * packet alignment. Other header and extension bytes remain mutable. */
    data[0] = (uint8_t)((data[0] & (uint8_t)~0x38u) | 0x20u);
    return mutated;
}

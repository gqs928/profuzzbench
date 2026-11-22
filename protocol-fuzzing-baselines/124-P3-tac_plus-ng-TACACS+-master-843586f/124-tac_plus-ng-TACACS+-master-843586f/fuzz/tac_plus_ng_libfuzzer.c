#include "../upstream/tac_plus-ng/headers.h"
#include "tac_plus_ng_packet_harness.h"

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <arpa/inet.h>

extern size_t LLVMFuzzerMutate(uint8_t *data, size_t size, size_t max_size);

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    (void)tacplus_ng_validate_packet(data, size);
    return 0;
}

/* Keep the outer TACACS+ frame coherent while mutating the body validators.
 * This lets shrinking reach zero/short bodies and exercises the upstream
 * authen/author/accounting length checks instead of getting filtered solely
 * because the fixed header's datalength stopped matching the test input. */
size_t LLVMFuzzerCustomMutator(uint8_t *data, size_t size, size_t max_size, unsigned int seed)
{
    size_t mutated;
    uint32_t wire_length;

    (void)seed;
    if (max_size < TAC_PLUS_HDR_SIZE)
        return 0;

    mutated = LLVMFuzzerMutate(data, size, max_size);
    if (mutated < TAC_PLUS_HDR_SIZE) {
        memset(data, 0, TAC_PLUS_HDR_SIZE);
        mutated = TAC_PLUS_HDR_SIZE;
    }

    data[0] = (uint8_t)(TAC_PLUS_MAJOR_VER | (data[0] & 0x0f));
    if (data[1] < TAC_PLUS_AUTHEN || data[1] > TAC_PLUS_ACCT)
        data[1] = (uint8_t)(TAC_PLUS_AUTHEN + (data[1] % 3));
    data[3] |= TAC_PLUS_UNENCRYPTED_FLAG;
    wire_length = htonl((uint32_t)(mutated - TAC_PLUS_HDR_SIZE));
    memcpy(data + 8, &wire_length, sizeof(wire_length));
    return mutated;
}

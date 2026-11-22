#include "../upstream/tac_plus-ng/headers.h"

#include "tac_plus_ng_packet_harness.h"

#include "../upstream/tac_plus-ng/packet.c"

#include <arpa/inet.h>
#include <stdlib.h>
#include <string.h>

int tacplus_ng_validate_packet(const uint8_t *data, size_t size)
{
    struct context ctx;
    tac_host host;
    tac_pak *input;
    uint32_t data_length;
    int bogus;

    if (data == NULL || size < TAC_PLUS_HDR_SIZE || size > TAC_PLUS_HDR_SIZE + 65535)
        return -1;
    if ((data[0] & TAC_PLUS_MAJOR_VER_MASK) != TAC_PLUS_MAJOR_VER)
        return -1;

    memcpy(&data_length, data + 8, sizeof(data_length));
    data_length = ntohl(data_length);
    if (data_length > 65535 || size != TAC_PLUS_HDR_SIZE + data_length)
        return -1;
    if (data[1] != TAC_PLUS_AUTHEN && data[1] != TAC_PLUS_AUTHOR && data[1] != TAC_PLUS_ACCT)
        return -1;

    memset(&ctx, 0, sizeof(ctx));
    memset(&host, 0, sizeof(host));
    ctx.host = &host;

    /* Match tac_read()'s allocation: fixed tac_pak plus the wire body length. */
    input = calloc(1, sizeof(*input) + data_length);
    if (input == NULL)
        return -1;
    input->length = (ssize_t)size;
    input->offset = (ssize_t)size;
    memcpy(&input->pak.tac, data, size);
    ctx.in = input;

    switch (input->pak.tac.type) {
    case TAC_PLUS_AUTHEN:
        bogus = authen_pak_looks_bogus(&ctx);
        break;
    case TAC_PLUS_AUTHOR:
        bogus = author_pak_looks_bogus(&ctx);
        break;
    case TAC_PLUS_ACCT:
        bogus = accounting_pak_looks_bogus(&ctx);
        break;
    default:
        free(input);
        return -1;
    }

    free(input);
    return bogus ? 0 : 1;
}

#ifndef NTPSEC_UDP_HARNESS_H
#define NTPSEC_UDP_HARNESS_H

#include <stddef.h>
#include <stdint.h>

enum ntpsec_input_result {
    NTPSEC_INPUT_REJECTED = 0,
    NTPSEC_INPUT_ACCEPTED = 1,
    NTPSEC_INPUT_OUTSIDE_RECVBUF = 2,
    NTPSEC_INPUT_INFRA_ERROR = 3
};

int ntpsec_udp_parse_one(const uint8_t *data, size_t size);

#endif

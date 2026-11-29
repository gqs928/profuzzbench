/*
 * Fuzz NTPsec 1.2.6's original ntpd/ntp_proto.c static parse_packet().
 * The production translation unit is included so the harness reaches the
 * exact upstream parser instead of a copied approximation.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NTPSEC_FUZZ_PARSE_PACKET_ONLY 1
#include "ntp_proto.c"

enum input_result {
    INPUT_REJECTED = 0,
    INPUT_ACCEPTED = 1,
    INPUT_OUTSIDE_RECVBUF = 2
};

static int
ntpsec_parse_one(const uint8_t *data, size_t size)
{
    struct recvbuf recvbuf;

    if (size > sizeof(recvbuf.recv_buffer))
        return INPUT_OUTSIDE_RECVBUF;

    memset(&recvbuf, 0, sizeof(recvbuf));
    if (size != 0)
        memcpy(recvbuf.recv_buffer, data, size);
    recvbuf.recv_length = size;

    return parse_packet(&recvbuf) ? INPUT_ACCEPTED : INPUT_REJECTED;
}

#ifndef NTPSEC_REPLAY
int
LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    (void)ntpsec_parse_one(data, size);
    return 0;
}
#else
int
main(int argc, char **argv)
{
    unsigned long accepted = 0;
    unsigned long rejected = 0;
    unsigned long outside = 0;
    int failed = 0;

    if (argc < 2) {
        fprintf(stderr, "usage: %s FILE...\n", argv[0]);
        return 2;
    }

    for (int i = 1; i < argc; i++) {
        uint8_t data[RX_BUFF_SIZE + 1];
        FILE *input = fopen(argv[i], "rb");
        if (input == NULL) {
            perror(argv[i]);
            failed = 1;
            continue;
        }
        size_t size = fread(data, 1, sizeof(data), input);
        if (ferror(input)) {
            perror(argv[i]);
            failed = 1;
            fclose(input);
            continue;
        }
        if (fclose(input) != 0) {
            perror(argv[i]);
            failed = 1;
            continue;
        }

        int result = ntpsec_parse_one(data, size);
        const char *label;
        switch (result) {
        case INPUT_ACCEPTED:
            accepted++;
            label = "ACCEPT";
            break;
        case INPUT_REJECTED:
            rejected++;
            label = "REJECT";
            break;
        default:
            outside++;
            label = "OUTSIDE_RECVBUF";
            break;
        }
        printf("%s\t%zu\t%s\n", argv[i], size, label);
    }

    printf("SUMMARY accepted=%lu rejected=%lu outside=%lu infrastructure_errors=%d\n",
           accepted, rejected, outside, failed);
    return failed ? 1 : 0;
}
#endif

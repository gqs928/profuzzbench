#define _FILE_OFFSET_BITS 64
#include "ntpsec_udp_harness.h"

#include <stdio.h>
#include <stdlib.h>

int
main(int argc, char **argv)
{
    unsigned long accepted = 0, rejected = 0, outside = 0, infra = 0;
    if (argc < 2) {
        fprintf(stderr, "usage: %s FILE...\n", argv[0]);
        return 2;
    }
    for (int i = 1; i < argc; i++) {
        FILE *f = fopen(argv[i], "rb");
        uint8_t *data;
        long length;
        int result;
        if (f == NULL || fseek(f, 0, SEEK_END) != 0 || (length = ftell(f)) < 0 ||
            fseek(f, 0, SEEK_SET) != 0) {
            if (f != NULL) fclose(f);
            fprintf(stderr, "INFRA_ERROR\t%s\n", argv[i]);
            infra++;
            continue;
        }
        data = malloc((size_t)length + 1);
        if (data == NULL || fread(data, 1, (size_t)length, f) != (size_t)length) {
            free(data);
            fclose(f);
            fprintf(stderr, "INFRA_ERROR\t%s\n", argv[i]);
            infra++;
            continue;
        }
        fclose(f);
        result = ntpsec_udp_parse_one(data, (size_t)length);
        free(data);
        switch (result) {
        case NTPSEC_INPUT_ACCEPTED: accepted++; printf("ACCEPT\t%s\t%ld\n", argv[i], length); break;
        case NTPSEC_INPUT_REJECTED: rejected++; printf("REJECT\t%s\t%ld\n", argv[i], length); break;
        case NTPSEC_INPUT_OUTSIDE_RECVBUF: outside++; printf("OUTSIDE_RECVBUF\t%s\t%ld\n", argv[i], length); break;
        default: infra++; printf("INFRA_ERROR\t%s\t%ld\n", argv[i], length); break;
        }
    }
    printf("SUMMARY accepted=%lu rejected=%lu outside=%lu infrastructure_errors=%lu\n",
           accepted, rejected, outside, infra);
    return infra == 0 ? 0 : 1;
}

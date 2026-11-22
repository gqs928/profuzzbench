#include <freeDiameter/freeDiameter-host.h>
#include <freeDiameter/libfdproto.h>

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static int parse_frame(const uint8_t *data, size_t size) {
    uint8_t *owned;
    uint8_t *cursor;
    struct msg *message = NULL;
    int result;

    if (size > 65535) {
        return 0;
    }
    owned = (uint8_t *)malloc(size == 0 ? 1 : size);
    if (owned == NULL) {
        abort();
    }
    if (size != 0) {
        memcpy(owned, data, size);
    }
    cursor = owned;
    result = fd_msg_parse_buffer(&cursor, size, &message);
    if (result == 0) {
        if (message == NULL || cursor != NULL) {
            abort();
        }
        fd_msg_free(message); /* frees the input buffer transferred to the message */
    } else {
        free(cursor);
    }
    return result;
}

int fd_bench_parse_stream(const uint8_t *data, size_t size) {
    size_t offset = 0;
    unsigned int frames = 0;

    if (size > 65535) {
        return 0;
    }
    while (offset < size && frames < 8) {
        size_t remaining = size - offset;
        size_t frame_size = remaining;

        if (remaining >= 4) {
            size_t declared = ((size_t)data[offset + 1] << 16) |
                              ((size_t)data[offset + 2] << 8) |
                              (size_t)data[offset + 3];
            if (declared >= 20 && declared <= remaining) {
                frame_size = declared;
            }
        }
        (void)parse_frame(data + offset, frame_size);
        offset += frame_size;
        frames++;
        if (frame_size == remaining) {
            break;
        }
    }
    return 0;
}

int LLVMFuzzerInitialize(int *argc, char ***argv) {
    (void)argc;
    (void)argv;
    if (fd_libproto_init() != 0) {
        abort();
    }
    return 0;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    (void)fd_bench_parse_stream(data, size);
    return 0;
}

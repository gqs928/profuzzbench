#include <errno.h>
#include <sanitizer/lsan_interface.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "fuzzing.h"
#include "diameter/s6a/ogs-diameter-s6a.h"

int open5gs_diam_parse_one(const uint8_t *data, size_t size);
int LLVMFuzzerInitialize(int *argc, char ***argv);
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size);

int open5gs_diam_parse_one(const uint8_t *data, size_t size)
{
    uint8_t *owned;
    uint8_t *cursor;
    struct msg *message = NULL;
    int result;

    if (size > 65535) return -1;
    owned = malloc(size == 0 ? 1 : size);
    if (owned == NULL) abort();
    if (size != 0) memcpy(owned, data, size);
    cursor = owned;

    result = fd_msg_parse_buffer(&cursor, size, &message);
    if (result != 0) {
        free(cursor);
        return -1;
    }

    result = fd_msg_parse_dict(message, fd_g_config->cnf_dict, NULL);
    fd_msg_free(message);
    return result == 0 ? 0 : 1;
}

int LLVMFuzzerInitialize(int *argc, char ***argv)
{
    (void)argc;
    (void)argv;
    __lsan_disable();
    initialize();
    ogs_log_install_domain(&__ogs_diam_domain, "diameter", OGS_LOG_NONE);
    if (fd_core_initialize() != 0) abort();
    if (fd_core_parseconf("/opt/open5gs-benchmark/diameter-fuzz.conf") != 0) abort();
    if (ogs_diam_message_init() != 0) abort();
    if (ogs_diam_s6a_init() != 0) abort();
    /* Suppress per-input expected parser rejects; sanitizer diagnostics remain visible. */
    fd_g_debug_lvl = FD_LOG_FATAL;
    __lsan_enable();
    return 0;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    (void)open5gs_diam_parse_one(data, size);
    return 0;
}

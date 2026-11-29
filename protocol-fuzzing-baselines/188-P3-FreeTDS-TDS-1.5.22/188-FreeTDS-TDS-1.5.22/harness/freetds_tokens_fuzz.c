#include <stdint.h>
#include <string.h>

#include <config.h>
#include <freetds/tds.h>

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    TDSCONTEXT *ctx;
    TDSSOCKET *tds;
    TDS_INT result_type = 0;

    if (size == 0 || size > 4096)
        return 0;

    ctx = tds_alloc_context(NULL);
    if (ctx == NULL)
        return 0;
    tds = tds_alloc_socket(ctx, 4096);
    if (tds == NULL) {
        tds_free_context(ctx);
        return 0;
    }
    (void) tds_iconv_open(tds->conn, "UTF-8", 0);
    if (size <= tds->out_buf_max) {
        memcpy(tds->in_buf, data, size);
        tds->in_pos = 0;
        tds->in_len = (unsigned) size;
        tds->state = TDS_READING;
        (void) tds_process_tokens(tds, &result_type, NULL, TDS_TOKEN_RESULTS);
    }
    tds_free_socket(tds);
    tds_free_context(ctx);
    return 0;
}

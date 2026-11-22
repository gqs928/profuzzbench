#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <krb5_asn1.h>

/* Mirrors the KDC's decode_AS_REQ/decode_TGS_REQ entry points in kdc/process.c.
 * Each decoded object is zero-initialized and freed after the decode attempt so
 * repeated malformed inputs do not accumulate partially allocated ASN.1 data.
 */
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    AS_REQ as_req;
    KDC_REQ tgs_req;
    size_t consumed = 0;

    memset(&as_req, 0, sizeof(as_req));
    (void)decode_AS_REQ(data, size, &as_req, &consumed);
    free_AS_REQ(&as_req);

    memset(&tgs_req, 0, sizeof(tgs_req));
    consumed = 0;
    (void)decode_TGS_REQ(data, size, &tgs_req, &consumed);
    free_TGS_REQ(&tgs_req);

    return 0;
}

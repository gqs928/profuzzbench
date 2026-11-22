#include <limits.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "iec60870_common.h"
#include "cs101_information_objects.h"

static struct sCS101_AppLayerParameters app_params = {
    1, /* Type ID */
    1, /* VSQ */
    2, /* COT, including originator address */
    0, /* originator address */
    2, /* common address */
    3, /* information object address */
    249 /* IEC 104 maximum ASDU size */
};

int
LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    if (size > INT_MAX)
        return 0;

    /* The public API takes a mutable pointer and retains it for this call. */
    uint8_t *mutable_data = (uint8_t *)malloc(size ? size : 1);
    if (mutable_data == NULL)
        return 0;

    if (size)
        memcpy(mutable_data, data, size);

    CS101_ASDU asdu = CS101_ASDU_createFromBuffer(&app_params, mutable_data, (int)size);
    if (asdu != NULL) {
        int count = CS101_ASDU_getNumberOfElements(asdu);
        if (count > 0 && count <= 127) {
            for (int i = 0; i < count; ++i) {
                InformationObject element = CS101_ASDU_getElement(asdu, i);
                if (element != NULL)
                    InformationObject_destroy(element);
            }
        }
        CS101_ASDU_destroy(asdu);
    }

    free(mutable_data);
    return 0;
}

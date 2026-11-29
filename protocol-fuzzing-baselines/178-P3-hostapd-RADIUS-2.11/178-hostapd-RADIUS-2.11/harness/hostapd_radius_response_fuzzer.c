#include "utils/includes.h"
#include "utils/common.h"
#include "radius/radius.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	struct radius_msg *msg = radius_msg_parse(data, size);
	if (!msg)
		return 0;

	struct radius_hdr *hdr = radius_msg_get_hdr(msg);
	(void) hdr->code;
	(void) radius_msg_get_attr(msg, RADIUS_ATTR_MESSAGE_AUTHENTICATOR, NULL, 0);
	(void) radius_msg_get_attr(msg, RADIUS_ATTR_EAP_MESSAGE, NULL, 0);
	radius_msg_free(msg);
	return 0;
}

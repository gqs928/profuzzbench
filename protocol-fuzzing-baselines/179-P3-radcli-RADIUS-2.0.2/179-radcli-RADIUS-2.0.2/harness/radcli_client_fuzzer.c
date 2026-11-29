#include <stddef.h>
#include <stdint.h>
#include <radcli/radcli2.h>

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	char authserver[] = "127.0.0.1:18121:baseline-secret";
	radcli_ctx *ctx = radcli_ctx_new(0);
	radcli_avp_list *send = NULL;
	radcli_request *request = NULL;
	const radcli_avp_list *reply;
	const void *response = NULL;
	size_t response_len = 0;

	if (ctx == NULL)
		return 0;
	if (radcli_ctx_set_opt_str(ctx, RADCLI_OPT_AUTHSERVER, authserver) != 0 ||
	    radcli_ctx_set_opt_int(ctx, RADCLI_OPT_RADIUS_TIMEOUT, 100) != 0 ||
	    radcli_ctx_set_opt_int(ctx, RADCLI_OPT_RADIUS_RETRIES, 0) != 0 ||
	    radcli_ctx_apply(ctx) != 0)
		goto done;

	if (size > 230)
		size = 230;
	send = radcli_avp_list_new();
	if (send == NULL ||
	    radcli_avp_add_str_by_num(send, ctx, PW_USER_NAME, 0, "baseline") != 0 ||
	    radcli_avp_add_bytes_by_num(send, ctx, PW_EAP_MESSAGE, 0, data, size) != 0)
		goto done;
	request = radcli_request_new(ctx, RADCLI_CODE_ACCESS_REQUEST, send);
	if (request == NULL)
		goto done;
	if (radcli_request_perform(request, RADCLI_REQUEST_NONE) == RADCLI_OK &&
	    radcli_request_code(request) == RADCLI_CODE_ACCESS_ACCEPT) {
		reply = radcli_request_attrs(request);
		(void)radcli_avp_get_bytes_by_num(reply, ctx, PW_EAP_MESSAGE, 0,
						  &response, &response_len);
	}

done:
	if (request != NULL)
		radcli_request_free(request);
	if (send != NULL)
		radcli_avp_list_free(send);
	radcli_ctx_free(ctx);
	return 0;
}

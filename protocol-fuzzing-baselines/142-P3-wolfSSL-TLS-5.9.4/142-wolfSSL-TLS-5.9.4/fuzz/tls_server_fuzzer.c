#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include <wolfssl/options.h>
#include <wolfssl/ssl.h>
#include <wolfssl/wolfio.h>
#include <wolfssl/certs_test.h>

struct input_state {
	const uint8_t *data;
	size_t size;
	size_t offset;
};

static int input_recv(WOLFSSL *ssl, char *buffer, int size, void *context)
{
	struct input_state *input = context;
	size_t remaining = input->size - input->offset;
	size_t amount = remaining < (size_t)size ? remaining : (size_t)size;

	if (amount == 0)
		return WOLFSSL_CBIO_ERR_WANT_READ;
	memcpy(buffer, input->data + input->offset, amount);
	input->offset += amount;
	return (int)amount;
}

static int output_send(WOLFSSL *ssl, char *buffer, int size, void *context)
{
	(void)ssl;
	(void)buffer;
	(void)context;
	return size;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	WOLFSSL_CTX *ctx;
	WOLFSSL *ssl;
	struct input_state input = {data, size, 0};

	if (size == 0 || size > 65535)
		return 0;
	if (wolfSSL_Init() != WOLFSSL_SUCCESS)
		return 0;
	ctx = wolfSSL_CTX_new(wolfTLS_server_method());
	if (ctx == NULL)
		return 0;
	if (wolfSSL_CTX_use_certificate_buffer(ctx, server_cert_der_2048,
			(long)sizeof_server_cert_der_2048, WOLFSSL_FILETYPE_ASN1) != WOLFSSL_SUCCESS ||
	    wolfSSL_CTX_use_PrivateKey_buffer(ctx, server_key_der_2048,
			(long)sizeof_server_key_der_2048, WOLFSSL_FILETYPE_ASN1) != WOLFSSL_SUCCESS) {
		wolfSSL_CTX_free(ctx);
		return 0;
	}
	wolfSSL_CTX_SetIORecv(ctx, input_recv);
	wolfSSL_CTX_SetIOSend(ctx, output_send);
	ssl = wolfSSL_new(ctx);
	if (ssl != NULL) {
		wolfSSL_SetIOReadCtx(ssl, &input);
		(void)wolfSSL_accept(ssl);
		wolfSSL_free(ssl);
	}
	wolfSSL_CTX_free(ctx);
	wolfSSL_Cleanup();
	return 0;
}

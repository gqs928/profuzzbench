#include <stddef.h>
#include <stdint.h>

#include <openssl/bio.h>
#include <openssl/err.h>
#include <openssl/ssl.h>

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	SSL_CTX *ctx;
	SSL *ssl;
	BIO *rbio;
	BIO *wbio;

	if (size == 0 || size > 65535)
		return 0;

	ctx = SSL_CTX_new(TLS_server_method());
	if (ctx == NULL)
		return 0;

	ssl = SSL_new(ctx);
	if (ssl == NULL) {
		SSL_CTX_free(ctx);
		return 0;
	}

	rbio = BIO_new_mem_buf(data, (int)size);
	wbio = BIO_new(BIO_s_mem());
	if (rbio == NULL || wbio == NULL) {
		BIO_free(rbio);
		BIO_free(wbio);
		SSL_free(ssl);
		SSL_CTX_free(ctx);
		return 0;
	}

	SSL_set_bio(ssl, rbio, wbio);
	SSL_set_accept_state(ssl);
	(void)SSL_do_handshake(ssl);

	SSL_free(ssl);
	SSL_CTX_free(ctx);
	ERR_clear_error();
	return 0;
}

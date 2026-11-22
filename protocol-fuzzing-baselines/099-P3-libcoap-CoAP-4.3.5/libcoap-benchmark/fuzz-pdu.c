#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <coap3/coap.h>

int LLVMFuzzerInitialize(int *argc, char ***argv) {
  (void)argc;
  (void)argv;
  coap_startup();
  atexit(coap_cleanup);
  return 0;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
  const size_t capacity = size < 64 ? 64 : size;
  coap_pdu_t *pdu = coap_pdu_init(COAP_MESSAGE_CON, (coap_pdu_code_t)COAP_REQUEST_GET, 0, capacity);
  if (pdu == NULL) return 0;
  (void)coap_pdu_parse(COAP_PROTO_UDP, data, size, pdu);
  coap_delete_pdu(pdu);
  return 0;
}

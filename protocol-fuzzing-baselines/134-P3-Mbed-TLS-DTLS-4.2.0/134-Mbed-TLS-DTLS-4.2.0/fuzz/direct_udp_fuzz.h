#ifndef MBEDTLS_DIRECT_UDP_FUZZ_H
#define MBEDTLS_DIRECT_UDP_FUZZ_H
#include <stddef.h>
int direct_udp_send(void *ctx, const unsigned char *buf, size_t len);
void direct_udp_set_peer(int server_socket, const void *peer, size_t peer_len);
#endif

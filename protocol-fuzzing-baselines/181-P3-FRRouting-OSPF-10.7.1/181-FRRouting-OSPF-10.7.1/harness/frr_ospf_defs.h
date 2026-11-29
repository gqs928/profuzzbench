#ifndef FRR_OSPF_FUZZ_DEFS_H
#define FRR_OSPF_FUZZ_DEFS_H

#ifndef _DEFAULT_SOURCE
#define _DEFAULT_SOURCE
#endif
#include <arpa/inet.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>

#define MSG_OK 0
#define MSG_NG 1
#define OSPF_VERSION 2
#define OSPF_HEADER_SIZE 24U
#define OSPF_LSA_HEADER_SIZE 20U
#define OSPF_LSA_KEY_SIZE 12U
#define OSPF_ROUTER_LSA_LINK_SIZE 12U
#define OSPF_ROUTER_LSA_MIN_SIZE 4U
#define OSPF_NETWORK_LSA_MIN_SIZE 8U
#define OSPF_SUMMARY_LSA_MIN_SIZE 8U
#define OSPF_AS_EXTERNAL_LSA_MIN_SIZE 16U
#define OSPF_HELLO_MIN_SIZE 20U
#define OSPF_DB_DESC_MIN_SIZE 8U
#define OSPF_LS_REQ_MIN_SIZE 0U
#define OSPF_LS_UPD_MIN_SIZE 4U
#define OSPF_LS_ACK_MIN_SIZE 0U
#define OSPF_MAX_LSA 12
#define OSPF_ROUTER_LSA 1
#define OSPF_NETWORK_LSA 2
#define OSPF_SUMMARY_LSA 3
#define OSPF_ASBR_SUMMARY_LSA 4
#define OSPF_AS_EXTERNAL_LSA 5
#define OSPF_AS_NSSA_LSA 7
#define OSPF_OPAQUE_LINK_LSA 9
#define OSPF_OPAQUE_AREA_LSA 10
#define OSPF_OPAQUE_AS_LSA 11
#define OSPF_MSG_HELLO 1
#define OSPF_MSG_DB_DESC 2
#define OSPF_MSG_LS_REQ 3
#define OSPF_MSG_LS_UPD 4
#define OSPF_MSG_LS_ACK 5
#define OSPF_AUTH_CRYPTOGRAPHIC 2
#define KEYCHAIN_MAX_HASH_SIZE 64
#define IS_DEBUG_OSPF_PACKET(...) 0
#define zlog_debug(...) ((void)0)
#define lookup_msg(...) ((const char *)"")

static const uint16_t ospf_packet_minlen[] = {0, 20, 8, 0, 4, 0};
static const uint16_t ospf_lsa_minlen[] = {0, 4, 8, 8, 8, 16, 0, 16, 0, 0, 0, 0};

struct ospf_header {
	uint8_t version;
	uint8_t type;
	uint16_t length;
	struct in_addr router_id;
	struct in_addr area_id;
	uint16_t checksum;
	uint16_t auth_type;
	union {
		uint8_t auth_data[8];
		struct { uint16_t zero; uint8_t key_id; uint8_t auth_data_len; uint32_t crypt_seqnum; } crypt;
	} u;
};

struct lsa_header {
	uint16_t ls_age;
	uint8_t options;
	uint8_t type;
	struct in_addr id;
	struct in_addr adv_router;
	uint32_t ls_seqnum;
	uint16_t checksum;
	uint16_t length;
};

struct router_lsa_link {
	struct in_addr link_id;
	struct in_addr link_data;
	struct { uint8_t type; uint8_t tos_count; uint16_t metric; } m[1];
};

struct router_lsa {
	struct lsa_header header;
	uint8_t flags;
	uint8_t zero;
	uint16_t links;
	struct { struct in_addr link_id; struct in_addr link_data; uint8_t type; uint8_t tos; uint16_t metric; } link[1];
};

struct ospf_ls_update { uint32_t num_lsas; };

_Static_assert(sizeof(struct ospf_header) == 24, "OSPF header layout mismatch");
_Static_assert(sizeof(struct lsa_header) == 20, "LSA header layout mismatch");

#endif

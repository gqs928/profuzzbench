#ifndef BIRD_AUTH_DEFS_H
#define BIRD_AUTH_DEFS_H

#include <arpa/inet.h>
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef unsigned int uint;
typedef unsigned char byte;

#define OSPF_AUTH_NONE 0
#define OSPF_AUTH_SIMPLE 1
#define OSPF_AUTH_CRYPT 2
#define ALG_HMAC 3
#define HMAC_MAGIC htonl(0x878FE1F3)
#define DROP(DSC, VAL) do { err_dsc = (DSC); err_val = (VAL); goto drop; } while (0)
#define DROP1(DSC) do { err_dsc = (DSC); goto drop; } while (0)
#define LOG_PKT_AUTH(...) ((void) 0)

struct ospf_proto { int unused; };
struct ospf_area { struct ospf_proto *po; };
struct password_item {
  u8 id;
  int alg;
  uint length;
  char password[64];
};
struct ospf_iface {
  struct ospf_area *oa;
  u8 autype;
  struct password_item *passwords;
  const char *ifname;
};
struct ospf_neighbor { u32 rid; u32 csn; };
struct ospf_packet { u8 version, type; u16 length; u32 routerid, areaid; u16 checksum; u8 instance_id, autype; };
struct ospf_auth_crypto { u16 zero; u8 keyid, len; u32 csn; };
union ospf_auth2 { u8 password[8]; struct ospf_auth_crypto c32; };

static struct password_item *password_find(struct password_item *pass, int active)
{ (void) active; return pass; }
static struct password_item *password_find_by_id(struct password_item *pass, u8 id)
{ return pass && pass->id == id ? pass : NULL; }
static int password_verify(struct password_item *pass, const u8 *actual, size_t len)
{ return pass && memcmp(pass->password, actual, len) == 0; }
static uint mac_type_length(int alg)
{ (void) alg; return 16; }
static int mac_verify(int alg, const char *key, uint key_len, const byte *data, uint data_len, const byte *mac)
{ (void) alg; (void) key; (void) key_len; (void) data; (void) data_len; (void) mac; return 1; }
static void memset32(void *ptr, u32 value, size_t words)
{ u32 *out = ptr; while (words--) *out++ = value; }
#define bug(...) abort()

#endif

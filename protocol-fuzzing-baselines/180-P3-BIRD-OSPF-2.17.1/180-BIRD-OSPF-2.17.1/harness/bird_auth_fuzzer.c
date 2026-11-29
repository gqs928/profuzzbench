#include "bird_auth_defs.h"

int ospf_pkt_checkauth2(struct ospf_neighbor *, struct ospf_iface *, struct ospf_packet *, uint);

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
  if (size < sizeof(struct ospf_packet) + sizeof(union ospf_auth2))
    return 0;

  struct ospf_proto proto = {0};
  struct ospf_area area = { .po = &proto };
  struct ospf_iface iface = { .oa = &area, .autype = data[15] % 3, .ifname = "fuzz0" };
  struct password_item password = { .id = 1, .alg = ALG_HMAC, .length = 8 };
  memcpy(password.password, "baseline", 8);
  iface.passwords = &password;
  struct ospf_neighbor neighbor = { .rid = 1, .csn = 0 };
  u8 *copy = malloc(size);
  if (!copy)
    return 0;
  memcpy(copy, data, size);
  ospf_pkt_checkauth2(&neighbor, &iface, (struct ospf_packet *) copy, (uint) size);
  free(copy);
  return 0;
}

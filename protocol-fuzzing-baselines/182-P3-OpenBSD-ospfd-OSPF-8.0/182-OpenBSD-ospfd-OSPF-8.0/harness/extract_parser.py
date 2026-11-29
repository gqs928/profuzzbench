#!/usr/bin/env python3
from pathlib import Path

root = Path(__file__).resolve().parents[1]
source = (root / "source/packet.c").read_text()
marker = "int\nospf_hdr_sanity_check("
start = source.find(marker)
if start < 0:
    raise SystemExit("OpenBSD ospf_hdr_sanity_check not found")
brace = source.find("{", start)
depth = 0
end = None
for index in range(brace, len(source)):
    if source[index] == "{":
        depth += 1
    elif source[index] == "}":
        depth -= 1
        if depth == 0:
            end = index + 1
            break
if end is None:
    raise SystemExit("unterminated OpenBSD parser function")
function = source[start:end]
out = root / "build/ospf_hdr_sanity_check.c"
out.parent.mkdir(parents=True, exist_ok=True)
out.write_text("""#ifndef _DEFAULT_SOURCE
#define _DEFAULT_SOURCE
#endif
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <string.h>
#include \"ospf.h\"

enum iface_type { IF_TYPE_POINTOPOINT, IF_TYPE_BROADCAST, IF_TYPE_NBMA,
                  IF_TYPE_POINTOMULTIPOINT, IF_TYPE_VIRTUALLINK };
#define IF_STA_DRORBDR 0x60
#define log_debug(...) ((void)0)
struct area { struct in_addr id; };
struct iface {
  enum iface_type type;
  struct area *area;
  char name[16];
  int state;
};
static const char *if_state_name(int state) { (void)state; return \"fuzz\"; }

""" + function + "\n")

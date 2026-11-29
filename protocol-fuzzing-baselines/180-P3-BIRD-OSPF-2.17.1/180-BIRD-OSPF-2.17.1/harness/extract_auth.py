#!/usr/bin/env python3
from pathlib import Path

root = Path(__file__).resolve().parents[1]
source = (root / "build/source/proto/ospf/packet.c").read_text()
name = "ospf_pkt_checkauth2"
at = source.find(name + "(")
start = source.rfind("static int", 0, at)
brace = source.find("{", at)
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
if at < 0 or start < 0 or end is None:
    raise SystemExit(f"BIRD function not found: {name}")
function = source[start:end].replace("static int\n", "int\n", 1)
(root / "build/bird_ospf_auth.c").write_text(
    '#include "bird_auth_defs.h"\n' + function + "\n"
)

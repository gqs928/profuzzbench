#!/usr/bin/env python3
from pathlib import Path

root = Path(__file__).resolve().parents[1]
source = (root / "build/source/ospfd/ospf_packet.c").read_text()
names = (
    "ospf_router_lsa_links_examin",
    "ospf_lsa_examin",
    "ospf_lsaseq_examin",
    "ospf_packet_examin",
)
parts = ['#include "frr_ospf_defs.h"\n']
for name in names:
    marker = name + "("
    at = source.find(marker)
    if at < 0:
        raise SystemExit(f"FRR parser function not found: {name}")
    start = source.rfind("static unsigned", 0, at)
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
    if start < 0 or end is None:
        raise SystemExit(f"could not extract FRR parser function: {name}")
    parts.append(source[start:end] + "\n")
(root / "build/frr_ospf_parser.c").write_text("\n".join(parts))

# OpenBSD ospfd 8.0 OSPFv2 header parser baseline

The profile fuzzes the unchanged `ospf_hdr_sanity_check` function from the official OpenBSD 8.0 `usr.sbin/ospfd/packet.c` source. A small harness supplies the configured interface and validates IPv4/OSPF header bounds before calling the target parser.

This is a source-level OSPF header parser baseline, not a complete `ospfd` daemon or neighbor state-machine baseline. The host does not grant `CAP_NET_RAW`, so raw IP protocol 89 delivery cannot be exercised here. The exact source archive hash and source paths are pinned in `source-lock.json`.

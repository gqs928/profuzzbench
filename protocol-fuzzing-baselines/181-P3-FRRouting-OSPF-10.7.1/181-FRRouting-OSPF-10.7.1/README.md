# FRRouting 10.7.1 OSPFv2 structural parser baseline

This profile fuzzes FRR's unchanged OSPF packet and LSA structural validators from the official 10.7.1 source archive. It covers all five OSPF packet types, packet length and authentication trailer bounds, LSA sequences, LSA type sizing/alignment, and Router-LSA link blocks.

It does not run `ospfd` as a raw-IP peer and makes no neighbor-state-machine claim. The host does not grant `CAP_NET_RAW`; this profile isolates the production parser functions so malformed OSPF payloads still reach FRR code.

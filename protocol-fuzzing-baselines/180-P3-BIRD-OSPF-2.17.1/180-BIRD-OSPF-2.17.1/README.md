# BIRD 2.17.1 OSPFv2 authentication parser profile

This profile extracts and fuzzes the unchanged `ospf_pkt_checkauth2` function from the pinned BIRD 2.17.1 source archive. The harness covers OSPFv2 authentication method selection, simple-password checks, cryptographic trailer bounds, key lookup, and sequence handling.

The harness supplies a fixed interface, one deterministic test key, and stubbed password/MAC helpers. It does not measure BIRD's cryptographic implementation, socket receive path, packet checksum validation, or OSPF neighbor state machine. The host does not grant `CAP_NET_RAW`, so this package is a source-level authentication component baseline rather than a complete OSPF peer benchmark.

See `ACCEPTANCE.md` for campaign, replay, and smoke results.

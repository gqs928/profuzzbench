# Seed provenance

The corpus includes three Libreswan scanner-template-derived IKEv2 inputs described in `cross-implementation/libreswan-header-seeds/README.txt`, plus a 28-byte IKEv2 header-only boundary input. The boundary case is based on the exact 28-byte minimum accepted by strongSwan's upstream `fuzz/fuzz_ike.c` (inputs shorter than 28 bytes return before packet construction); it uses version `0x20`, exchange type `0x22`, initiator flag `0x08`, and a matching 28-byte length. This is a header/parser boundary seed, not a complete SA_INIT exchange. Per-file digests are recorded beside the corpus.

The Libreswan-derived payloads deliberately randomize the body while keeping the header and declared length consistent, matching the official Libreswan test scanner's stated test strategy. No seed is claimed to be a complete interoperable IKE negotiation.

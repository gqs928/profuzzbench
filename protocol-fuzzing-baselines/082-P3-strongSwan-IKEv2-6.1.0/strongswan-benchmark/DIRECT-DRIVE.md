# Direct IKEv2 packet parser path

The upstream `fuzz/fuzz_ike.c` target treats each fuzz input as IKEv2 packet bytes, creates a packet object, then invokes strongSwan's production `message_create_from_packet`, `parse_header`, and `parse_body` implementations. The existing 61-second short run, 1,801-second formal run, and final-corpus replay all use this same target path.

This validates IKE packet input at parser/component scope. It does not start charon, test a UDP/500 listener, or establish a complete IKE_SA_INIT/SA_AUTH exchange.

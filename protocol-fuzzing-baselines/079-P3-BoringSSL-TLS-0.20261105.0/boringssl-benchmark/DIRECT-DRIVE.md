# Direct TLS server protocol-input path

The upstream `fuzz/server.cc` target constructs a server-role `TLSFuzzer`. For every test input, `TLSFuzzer::TestOneInput` places the TLS peer bytes in a memory BIO and invokes BoringSSL's production `SSL_do_handshake` state machine; successful handshakes proceed through `SSL_read` as well. The matching 60-second short run and 1,805-second formal run use this same target path.

This validates TLS bytes entering BoringSSL's server parser/state machine. It does not expose a TCP listener or measure external transport. The upstream `FUZZ=1` mode relaxes production cryptographic constraints, so results apply to the upstream fuzz target.

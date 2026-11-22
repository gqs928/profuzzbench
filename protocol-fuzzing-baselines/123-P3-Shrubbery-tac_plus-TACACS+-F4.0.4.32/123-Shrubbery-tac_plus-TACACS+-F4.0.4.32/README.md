# TACACS+ / Shrubbery tac_plus F4.0.4.32

This is the independent #123 protocol delivery package. It contains the exact upstream release archive and a clean extracted source snapshot with one documented harness-only timeout change, the packet framing harness, synthetic seeds, full build/preflight/formal evidence, and the final 61-input replay.

The harness calls the upstream `read_packet()` from `packet.c` through an `AF_UNIX/SOCK_STREAM` socketpair. It exercises the 12-byte TACACS+ header checks, major-version and declared-length limits, stream body read, first-packet sequence validation, and body decryption. It does not start the TACACS+ daemon, exercise the TCP listener or TLS, or execute the later authentication/authorization/accounting state machines. Any conclusion is limited to this framing/decryption seam.

The seed generator creates 21 deterministic synthetic packets from RFC 8907 layouts and released source structures. It includes accepted and intentionally rejected frames, encrypted bodies using the harness test secret, header/body size boundaries, and major-version/sequence cases. No captured packets, real shared secrets, or credentials are included. `seeds/SEED-MANIFEST.tsv` records expected classification, construction basis, length, and SHA-256.

See [ACCEPTANCE.md](ACCEPTANCE.md) for scope and evidence, [UPSTREAM.txt](UPSTREAM.txt) for version provenance, and [CLEANUP.txt](CLEANUP.txt) for image/cache cleanup. Framework lessons remain in the central experience library and are intentionally not duplicated here.

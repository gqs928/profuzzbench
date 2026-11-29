# LibreSSL TLS 4.4.1 Baseline

Recommended-order item 141. The official portable LibreSSL 4.4.1 release archive is stored in `upstream/`; its SHA-256 matches the GitHub release digest. The detached PGP signature is preserved but was not verified because the signing key is not available locally.

The target is a process-local server-side TLS handshake harness calling `SSL_do_handshake()` with a memory BIO. LibreSSL crypto and SSL objects were built with Clang 21, libFuzzer coverage instrumentation, ASan, and UBSan. The corpus contains three TLS 1.2 ClientHello records captured locally. This target does not implement a network listener or represent a complete TLS server.

See `results/formal/run.log`, `results/replay-seeds.log`, and the final-corpus replay and post-run smoke logs for acceptance evidence. Docker was unavailable, so no image was created for this item.

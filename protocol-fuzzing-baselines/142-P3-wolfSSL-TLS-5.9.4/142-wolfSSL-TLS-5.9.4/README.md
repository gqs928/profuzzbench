# wolfSSL TLS 5.9.4 Baseline

Recommended-order item 142. The wolfSSL 5.9.4 source ZIP is preserved in `upstream/`; its digest matches the existing verified source lock and the official download checksum. The source is compiled locally with Clang 21 coverage instrumentation, ASan, and UBSan.

The target calls wolfSSL's server handshake entry, `wolfSSL_accept()`, using a memory receive callback over three captured TLS 1.2 ClientHello records. It loads wolfSSL's bundled RSA test certificate and private key so the handshake reaches client negotiation. It is an in-process handshake target, not a network server benchmark. `results/preflight/with-certificate.log` records the corrected harness reaching broader coverage than the earlier no-certificate attempt, preserved in `results/formal/attempt-01-no-certificate.log`. The 1801-second formal run, final corpus replay, and exactly 100-run smoke completed without ASan/UBSan findings. See `ACCEPTANCE.md` for full metrics.

Docker was unavailable, so no image was created for this item.

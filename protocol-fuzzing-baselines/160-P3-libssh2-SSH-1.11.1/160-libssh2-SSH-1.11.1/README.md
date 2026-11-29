# libssh2 SSH 1.11.1 Fuzz Baseline

Recommended-order item 160. Source and crypto-backend hashes are recorded in `source-lock.json`; the captured SSH server KEXINIT seed is listed in `seeds-manifest.json`.

The target is the upstream OSS-Fuzz `ssh2_client_fuzzer` running libssh2's client handshake over a socketpair. It is an in-process SSH handshake/parser target, not an external SSH service or complete authenticated session. Build with `bash fuzz/build.sh`; see `ACCEPTANCE.md` for the campaign, replay, smoke, and timeout finding.

The formal run used libFuzzer fork mode so timeouts could be isolated and counted while exploration continued. The timeout reproducer and repeated replay logs are preserved under `results/formal/`.

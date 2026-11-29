# ngtcp2 / nghttp3 HTTP/3 Fuzz Baseline

This package records recommended-order item 138. Its HTTP/3 parser coverage comes from the official nghttp3 v1.19.0 `fuzz_http3serverreq` and `fuzz_qpackdecoder` targets, built with Clang 21, libFuzzer, ASan, and UBSan. The package also locks ngtcp2 v1.26.0 and OpenSSL 4.1.0 as related project context and dependencies; those versions do not mean the two formal targets exercise the QUIC transport or a complete HTTP/3 exchange.

Exact commits, release archives, hashes, and submodule pins are recorded in `fuzz/source-lock.json`; build toolchain details are in `fuzz/toolchain-lock.json`. Formal runs and per-target replay/smoke evidence are retained in `results/`. See `ACCEPTANCE.md` for target boundaries and final measurements.

No Docker image was created for this item because the Docker daemon was unavailable.

# GnuTLS TLS 3.8.13 Baseline

Recommended-order item 146. GnuTLS 3.8.13 and Nettle 3.10.2 source archives, detached signatures, and official signing key material are included in `upstream/`. The GnuTLS and Nettle signatures were verified using the keyrings inherited from the completed DTLS baseline. Nettle, GnuTLS, and the upstream fuzz target are built with Clang 21 coverage instrumentation, ASan, and UBSan.

The target is GnuTLS's upstream `gnutls_handshake_server_fuzzer`, configured for TLS 1.3. Inputs use the upstream eight-byte encryption-level/length envelope followed by a TLS 1.3 ClientHello handshake message. `results/raw-clienthello-records/` preserves the captured TLS records from which the fuzz inputs were made. The target is an in-process handshake parser, not a network listener or full TLS server benchmark.

The build uses the release's included libtasn1 and libunistring implementations, with p11-kit, IDN, Brotli, zstd, and zlib support disabled to avoid unavailable host development packages. GnuTLS and Nettle are linked statically from instrumented builds. `ldd -r` reports no unresolved symbols; GMP remains an uninstrumented host runtime dependency.

The 1,801-second formal run completed 360,080 executions (199 exec/s), `cov=15578`, `ft=25507`, 548 new units, and 474 MiB peak RSS. Final corpus replay completed 358 runs; the post-run smoke completed exactly 100 runs and added 12 temporary units. ASan reported nothing. UBSan reported 41 function-pointer type mismatch diagnostics in Nettle generic hash callback paths during the formal run and final replay, and 34 during smoke; these findings are preserved and disclosed in `ACCEPTANCE.md`.

The official GnuTLS and Nettle signatures were verified. Docker was unavailable, so no image or container was created for this item.

A separate loopback TLS 1.3 service entry is documented in `RUN_ENTRY.md`. The five-second direct check passed on 2026-12-08. The prior in-process formal run and its Nettle UBSan findings remain separate; a 30-minute network service-path run remains pending.


## Standard direct-drive entry

Run `./run.sh OUTDIR DURATION_SECONDS SEED` to reuse the loopback TLS server profile and capture seed. It builds the ordinary server in a temporary directory when absent; the existing in-process sanitizer profile remains separate. The TLS version, handshake, server counters, and fuzz response summaries are saved under OUTDIR.

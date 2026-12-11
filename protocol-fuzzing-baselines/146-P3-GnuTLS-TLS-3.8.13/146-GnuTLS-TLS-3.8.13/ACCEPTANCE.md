# Acceptance: GnuTLS TLS 3.8.13

## Loopback TLS service path (2026-12-08)

`fuzz/direct_tls_server.c` is built separately as an ordinary GnuTLS 3.8.13 TLS 1.3 server bound only to `127.0.0.1`. The driver sends captured and mutated TLS 1.3 ClientHello records over TCP into GnuTLS's server-side handshake path. The wrapper first completes a valid TLS 1.3 handshake, checks server liveness and shutdown, and records client/server counters. This standalone service has no sanitizer or source coverage instrumentation; retain the in-process libFuzzer/Nettle UBSan results below as a distinct profile.

Reproduce with `fuzz/build_direct_server.sh EMPTY_ASCII_BUILD_DIRECTORY` and `fuzz/run_direct_tls.sh OUTPUT_DIRECTORY [FUZZ_SECONDS]`. Build dependencies and outputs use an ASCII `/tmp` path.

Five-second short check: valid TLS 1.3 handshake with `TLS_AES_256_GCM_SHA384`; 3,530 mutated TCP requests, 3,306 complete handshake records returned, 0 timeouts and 0 connection errors. Evidence: `results/direct-tls-preflight-5s-r2-20261207/`.

A separate 30-minute service-path formal run completed on 2026-12-08 in `results/direct-tls-formal-30m-20261208/` using the previously built ordinary server at `/tmp/gnutls-146-direct-r2-20261207`. In 1,800 seconds the driver sent 1,610,279 mutated TLS 1.3 ClientHello requests and received 1,501,867 complete handshake records, with 0 alerts, 0 timeouts, and 0 connection errors. A separate valid TLS 1.3 handshake negotiated `TLS_AES_256_GCM_SHA384`. Server FINAL counters were 1,610,280 connections (including that valid handshake), 1 completed valid handshake, and 1,610,279 rejected or incomplete mutated sessions; the server remained live during the run and exited normally during cleanup. The service binary had no sanitizer or coverage instrumentation; the in-process results below are a separate profile.

## Target

Clang 21 libFuzzer with ASan and UBSan runs the upstream `gnutls_handshake_server_fuzzer` for a TLS 1.3 server handshake parser. Inputs use the upstream eight-byte envelope (32-bit encryption level and 32-bit handshake length) followed by ClientHello handshake bytes. Three captured TLS 1.3 ClientHello records are preserved alongside the reframed seeds. This is an in-process parser, not a network listener or a complete TLS server session.

GnuTLS 3.8.13 and Nettle 3.10.2 signatures were verified with `gpgv`. Both projects were statically linked from Clang-instrumented builds. GMP is a host runtime dependency and is not instrumented; `ldd -r` found no unresolved symbols.

## Formal Run

Command: `./fuzz/gnutls_handshake_server_fuzzer -max_total_time=1800 -max_len=65535 -print_final_stats=1 results/formal/corpus`

- Elapsed: 1,801 seconds
- Executions: 360,080 (199 exec/s)
- libFuzzer feedback: `cov=15578`, `ft=25507`
- New units: 548
- Final corpus: 357 files; replay initialized 358 executions
- Peak RSS: 474 MiB
- Exit: 0
- ASan findings: none observed
- UBSan: 41 function-pointer type mismatch diagnostics in Nettle generic hash callback paths

The UBSan diagnostics are retained and were reproducible in seed replay, final corpus replay, and post-run smoke. They concern function-pointer type mismatches when generic EdDSA/hash code calls Nettle hash implementations; this report does not infer exploitability or severity.

## Replay And Smoke

The initial seed replay completed all three seeds. Final corpus replay completed all 358 executions with exit code 0 and no crash; it reproduced 41 UBSan diagnostics and no ASan report. The independent post-run smoke completed exactly 100 runs, added 12 units to its temporary corpus, reproduced 34 UBSan diagnostics, and produced no ASan report.

## Source And Cleanup

The official GnuTLS 3.8.13 and Nettle 3.10.2 detached signatures were verified. Docker was unavailable; no image or container was created for this target, so there was no image to remove.


## Common entry refresh — 2026-12-10

`./run.sh OUTDIR DURATION_SECONDS SEED` with `5 146` completed a TLS 1.3 handshake and exited 0. It sent 4,620 mutated ClientHello records and received 4,320 complete handshake records, with zero alerts, timeouts, or connection errors. The seed passes through the existing TLS mutator. The pre-existing same-path 1,800-second TLS-service campaign remains the formal result; the 41 historical Nettle UBSan function-pointer diagnostics remain separate and preserved.

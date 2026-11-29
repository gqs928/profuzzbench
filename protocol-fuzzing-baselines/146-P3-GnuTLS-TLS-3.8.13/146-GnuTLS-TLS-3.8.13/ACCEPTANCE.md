# Acceptance: GnuTLS TLS 3.8.13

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

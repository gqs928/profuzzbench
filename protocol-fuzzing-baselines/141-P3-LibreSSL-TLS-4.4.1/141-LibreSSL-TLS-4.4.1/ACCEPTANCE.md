# Acceptance: LibreSSL TLS 4.4.1

## Loopback TLS service path (2026-12-07)

`fuzz/direct_tls_server.c` builds a separate, non-sanitized LibreSSL 4.4.1 TLS 1.2 server bound only to `127.0.0.1`. `fuzz/direct_tls_fuzz.py` mutates captured ClientHello records and sends them through TCP to the server's `SSL_accept()` path. This service profile supplements the in-process `SSL_do_handshake()` profile below; external mutation does not provide libFuzzer coverage feedback, and the standalone server is not sanitizer-instrumented.

The reproducible entry is `fuzz/run_direct_tls.sh OUTPUT_DIRECTORY [FUZZ_SECONDS]`. It starts the server, completes a normal TLS 1.2 handshake, sends mutated ClientHello records, records server and client summaries, and stops the server on exit. Build assets are created by `fuzz/build_direct_server.sh EMPTY_ASCII_BUILD_DIRECTORY`.

Five-second short check: valid TLS 1.2 handshake completed with `ECDHE-RSA-AES256-GCM-SHA384`; 1,464 mutated TCP requests, 1,454 complete TLS records returned, including 1,256 handshake records and 198 alerts; 0 timeouts and 0 connection errors. Evidence is in `results/direct-tls-preflight-5s-20261207/`.

The 30-minute loopback service-path run completed 1,800 seconds. Client totals: 455,251 mutated TCP requests, 452,414 complete TLS records returned (389,448 handshake records and 62,966 alerts), 0 timeouts and 0 connection errors. Server totals: 455,252 connections, including the separate valid handshake; 1 completed handshake, 455,251 rejected/incomplete mutated sessions; normal server shutdown. Evidence is in `results/direct-tls-formal-30m-20261207/`.

During this long run, the live wrapper file was edited to add post-run assertions. The client reached its full 1,800-second deadline and wrote its summary, but the wrapper process returned a shell syntax error during the concurrent file edit before saving `server.final.log`. The server log itself contains the final counters; the final log was preserved and all client/server consistency checks were independently run and passed afterward. A fresh five-second wrapper run then passed with exit 0 in `results/direct-tls-preflight-5s-wrapper-final-20261208/`. The TLS service campaign had no timeout or socket errors.

The final wrapper recheck also passed after adding server exit and evidence assertions: 5 seconds, 1,299 requests, 1,292 complete TLS records (1,115 handshake records, 177 alerts), 0 timeouts and 0 connection errors; the independent valid TLS 1.2 handshake completed. Evidence: `results/direct-tls-preflight-5s-wrapper-final-20261208/`.

## Target

Clang 21 libFuzzer with ASan/UBSan drives `SSL_do_handshake()` on a fresh LibreSSL server-side `SSL` object backed by an input memory BIO and output memory BIO. Three captured TLS 1.2 ClientHello records seed the target. This covers in-process TLS handshake processing and does not include a network listener, peer authentication completion, or a full server session.

## Formal Run

Command: `./fuzz/tls_server_fuzzer -max_total_time=1800 -max_len=65535 -print_final_stats=1 results/formal/corpus`

- Elapsed: 1,801 seconds
- Executions: 9,384,750 (5,210 exec/s)
- libFuzzer feedback: `cov=5660`, `ft=10634`
- New units: 1,341
- Final corpus: 427 files on disk; libFuzzer replay initialized 429 executions
- Peak RSS: 470 MiB
- Exit: 0
- ASan/UBSan findings: none observed

## Replay And Smoke

The final corpus replay used `-runs=0`, completed 429 executions, and found no sanitizer errors. The independent post-run smoke used three initial seeds and exactly `-runs=100`; it completed 100 executions, added eight units to its temporary smoke corpus, and found no sanitizer errors.

The initial seed replay completed all three files with no sanitizer findings. The formal run and all replay logs are included under `results/`.

## Source

The source archive hash matches the official GitHub release digest. The detached PGP signature is preserved but could not be verified because the signing key was unavailable locally. Docker was unavailable; no image was created for this target.


## Common entry refresh — 2026-12-10

`./run.sh OUTDIR DURATION_SECONDS SEED` with `5 141` completed a TLS 1.2 handshake and exited 0. Over the 5-second mutation phase it sent 1,371 ClientHello records, received 1,362 TLS records including 1,178 handshake records and 184 alerts, and recorded zero timeouts or connection errors. The seed now passes through the existing TLS mutator. The pre-existing same-path 1,800-second TLS-service campaign remains the formal result; this short check uses the same real loopback `SSL_accept()` path.

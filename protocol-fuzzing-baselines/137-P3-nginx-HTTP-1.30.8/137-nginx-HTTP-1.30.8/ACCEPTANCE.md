# Acceptance: nginx HTTP/1.30.8

- **Source:** official nginx 1.30.8 release archive; SHA-256 `f867314ada32e717b949930859656c48a72dc6657aec598db58af2f98a40e1c1`.
- **Target and scope:** upstream Google OSS-Fuzz `http_request_fuzzer`, using a protobuf request/reply representation and fake connections. It exercises in-process HTTP request and proxy/upstream code paths, not a production listener or complete TCP session.
- **Tooling:** Clang 21.1.8, libFuzzer, ASan, and UBSan.
- **Preflight:** 62 seconds; 942,911 executions; 15,208 executions/second; peak RSS 506 MiB. Evidence: `results/preflight.log`.
- **Preflight findings:** UBSan reported null-pointer argument use at `src/core/ngx_string.c:84`, indirect-call type mismatches in `src/core/ngx_output_chain.c`, and misaligned `uint32_t` loads in `src/http/ngx_http_parse.c`. LSan reported 7,487,872 bytes in 58,499 allocations rooted in `ngx_http_upstream_connect` / `ngx_create_pool`. The leak accumulated across persistent harness inputs; the harness manually finalizes fake requests without fully simulating upstream connection destruction. The empty `crash-da39a3ee6e5b4b0d3255bfef95601890afd80709` file is not a reproducer.
- **Formal run:** 1,802 seconds; 8,561,882 executions; 4,751 executions/second; final `cov=6763`, `ft=11783`; 8,124 new units; peak RSS 530 MiB; exit code 0. The command set `ASAN_OPTIONS=detect_leaks=0:symbolize=1` because preflight traced LSan accumulation to the persistent harness. ASan and UBSan remained enabled. Evidence: `results/formal/run.log`.
- **Corpus and smoke:** all 4 original seeds replayed (5 executions including the libFuzzer initialization unit); the 6,227-file generated corpus replay completed 6,471 executions. The corrected post-run smoke used the 4 initial seeds and completed exactly 100 runs; it reproduced null-pointer and indirect-call type-mismatch UBSan reports. Logs: `results/replay-seeds.log`, `results/replay-final-corpus.log`, and `results/smoke-100-post-seeds.log`. `results/smoke-100-post.log` records the earlier full-corpus pass and is not counted as a 100-run smoke.
- **Formal findings:** UBSan emitted 23 diagnostics across the request parser and output chain, including the three classes listed above. Replay and smoke reproduced UBSan findings. No ASan memory error or non-empty crash artifact occurred. LSan was disabled in the formal campaign and is therefore not evaluated there.
- **Containers/images:** no container or image was created; Docker daemon was unavailable.

The formal run is not considered sanitizer-clean. No finding here alone establishes production impact or security severity.

## Loopback TCP service-path supplement (2026-12-07)

- **Server:** separately built nginx 1.30.8 from the same official release archive, using the packaged source snapshot and a minimal HTTP/1 static-file configuration on `127.0.0.1`. Build command, version, and configure options are retained in `results/direct-tcp-build.log`.
- **Driver:** `direct_tcp_fuzz.py` decodes field 1 (`request`) from the upstream OSS-Fuzz `HttpProto` protobuf seeds and generated formal corpus, applies deterministic byte mutations, then sends each HTTP byte stream over a fresh loopback TCP connection. The protobuf `reply` field is not sent to nginx; the real nginx response is collected and status codes are counted.
- **Short check:** 10 seconds, exactly 100 requests, 26,999 response bytes, 95 HTTP responses (`200`: 4, `400`: 86, `404`: 5), 0 client I/O errors. Nginx started and exited normally.
- **Thirty-minute service-path run:** 1,800.101 seconds, 78,514 requests, 21,060,501 response bytes, 75,056 HTTP responses, 0 client I/O errors. Statuses: `200`: 5,348; `400`: 65,823; `404`: 3,492; `405`: 279; `501`: 10; `505`: 104. Full server diagnostics and progress are in `results/direct-tcp-formal.log`.
- **Seed replay:** all 4 original protobuf seeds decoded and sent over TCP; 1,022 response bytes, 4 HTTP responses (`200`: 1, `400`: 1, `404`: 2), 0 client I/O errors.
- **Scope and findings:** this proves HTTP/1 processing through the actual nginx TCP listener and response path with a deterministic external mutational driver. The standalone server binary is not ASan/UBSan instrumented and the external driver does not receive coverage feedback. The existing fake-connection libFuzzer formal campaign and its UBSan/LSan findings remain separately scoped and unchanged; this supplement does not reclassify them.


## Common entry refresh — 2026-12-10

`./run.sh OUTDIR DURATION_SECONDS SEED` with `5 322` exited 0 after 5.056 seconds: 156 requests, 41,459 response bytes, 149 HTTP responses (129 status 400, 10 status 200, 9 status 404, 1 status 405), and zero client I/O errors. Missing static paths yield expected 404 server log entries. The numeric seed is passed to the mutator. Existing 1,800-second service-path formal evidence remains applicable; instrumented OSS-Fuzz UBSan/LSan findings remain separately retained.

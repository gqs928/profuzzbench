# Acceptance: lighttpd HTTP/1.4.85

- **Source:** official lighttpd 1.4.85 release archive; SHA-256 `18de51b393bac4a6827879e1a7ff377c169e414bae92cd245091d80fc2601d13`.
- **Target and scope:** upstream in-process HTTP request parser fuzz target. This is not a listener, TCP session, or end-to-end server benchmark.
- **Tooling:** Clang 21, libFuzzer, AddressSanitizer, and UndefinedBehaviorSanitizer; build and Meson configuration evidence is in `results/build.log` and `results/meson-configure.log`.
- **Formal run:** 1,802 seconds; 94,812,045 executions; 52,614 executions/second; final `cov=1585`, `ft=6686`; peak RSS 367 MiB. Evidence: `results/formal/run.log`.
- **Corpus and smoke:** final corpus replay processed 1,407 files in 1,408 executions. The corrected post-run smoke used the 25 initial seeds and completed exactly 100 runs; evidence is `results/smoke-100-post-seeds.log`. Initial seed replay and the earlier full-corpus replay log are also retained under `results/`.
- **Findings:** no crash artifact or ASan/UBSan report in the formal run, replay, or post-run smoke.
- **Containers/images:** no container or image was created; Docker daemon was unavailable.

## Loopback TCP service-path supplement (2026-12-07)

- **Driver:** `direct_tcp_fuzz.py` strips the parser-only options byte from each seed, mutates the remaining HTTP/1 bytes, and sends them over real loopback TCP to the packaged lighttpd 1.4.85 listener. The standalone server process uses a temporary local document root; request bytes, HTTP response count, client I/O errors, and server diagnostics are retained separately.
- **Short check:** 10 seconds; 88 requests, 4,886 request bytes, 69 HTTP responses, 0 client I/O errors. Server log records normal startup and shutdown.
- **Thirty-minute service-path run:** 1,800 seconds; 14,930 requests, 866,996 request bytes, 11,689 HTTP responses, 0 client I/O errors. The listener started and shut down normally. Malformed requests produced HTTP 400 protocol rejects; these are target behavior and are preserved in `results/direct-tcp-runtime/server-error.log`.
- **Seed replay:** all 25 source seeds sent over TCP; 1,177 request bytes, 20 HTTP responses, 0 client I/O errors.
- **Scope:** this campaign establishes HTTP/1 request handling through the lighttpd TCP accept/read/response path. The packaged production server binary is not sanitizer-instrumented, and the external-process mutational driver is not coverage-guided. The original 1,802-second in-process parser run remains the ASan/UBSan result and does not represent TCP service-path coverage.

The numbers describe this in-process target and are not directly comparable to full-server throughput.


## Common entry refresh — 2026-12-10

`./run.sh OUTDIR DURATION_SECONDS SEED` with `5 321` exited 0 after 5 seconds of loopback HTTP/1 service fuzzing: 32 requests, 1,794 request bytes, 22 HTTP responses, and zero I/O errors. The numeric seed is now passed to the mutator. Existing 1,800-second direct-TCP formal evidence uses the same service path.

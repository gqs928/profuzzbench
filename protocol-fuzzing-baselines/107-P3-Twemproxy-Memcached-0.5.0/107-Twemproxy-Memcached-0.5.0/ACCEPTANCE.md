# #107 acceptance evidence

- Upstream Twemproxy release tag, exact commit, version output, and source archive hash are recorded in the build lock and source manifest.
- AFLNet patch stack applies with zero fuzz; the Memcached parser unit test, Twemproxy `make check`, seed generation, and seed SHA-256 checks passed.
- The fixed 60-second preflight measured 60.056 seconds and passed SET/GET/INCR/DELETE smoke, 11 seed replays, and 11 queue replays.
- The formal AFLNet marker timer measured 1,800.243 seconds; `duration-control.json` records the timer anchor, stop reason, shutdown duration, and exit code.
- Formal fuzzer result: 1,309 executions, 11 response-state paths, 100% reported stability, 0 unique crashes, 0 unique hangs, and 0.00% engine bitmap feedback. No source coverage is claimed.
- Corrected replay reports cover all 11 initial seeds and all 11 final queue items with zero replay failures; all 22 Twemproxy process-alive checks passed. Per-sample response, EOF, and timeout events remain recorded.
- Before/after protocol smoke, seed hashes, listener shutdown, reset-hook timings, target logs, queue, source, and built binaries are included.
- ZIP CRC, internal SHA-256 manifest, and external ZIP SHA-256 sidecar must verify before delivery. The exact campaign image and reclaimable builder cache are removed after validation.

## Interpretation

AFLNet used black-box Memcached response-state feedback. `bitmap_cvg=0%` does not measure Twemproxy source coverage. `cycles_done=0` and 11 paths limit comparability. EOF and timeout outcomes are kept separate from process exits. The corrected PID telemetry is documented in `corrections/replay-pid-telemetry.md`; the original report remains available for audit.

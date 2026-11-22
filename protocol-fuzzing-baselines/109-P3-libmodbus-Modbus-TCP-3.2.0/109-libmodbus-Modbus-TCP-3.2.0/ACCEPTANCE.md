# Acceptance record: #109 libmodbus Modbus/TCP 3.2.0

## Required checks

- Source release and exact commit match the official `v3.2.0` tag; archive hash is recorded.
- AFLNet, the custom MBAP parser and the parser regression test build; the parser handles a zero-byte testcase without exiting.
- The deterministic seed manifest validates; valid and malformed MBAP inputs are distinguished.
- The result mount is writable by the container's effective UID/GID before the target or fuzzer starts; a permission failure is classified as infrastructure setup, not a target failure.
- FC03 read, FC06 write and an illegal-function exception pass against the real server before and after the campaign.
- The formal fuzzer completes the requested 1,800 mutation seconds; the timer anchor, shutdown time, exit code, stats and per-test reset log are retained.
- Initial seeds and the final queue are replayed in fresh target processes; sanitizer findings, no-response results and target liveness are classified per sample.
- Seed hashes remain unchanged and the loopback listener closes after the run.

## Scope

This is Modbus/TCP only. The fuzz target is upstream libmodbus through the included TCP server harness, not RTU or serial interfaces. AFLNet uses black-box response-state feedback; its bitmap is not a source-coverage measure. ASan/UBSan findings must be separated from protocol exceptions, EOF, timeout and harness failures.

## Formal result

See `evidence/formal/` for the timer and fuzzer counters, seed and queue replay, reset measurements, smoke checks and final listener state. This package is accepted only if every required check passes and any limitations are stated in the run summary.

The formal timer measured 1,800.168 seconds; AFLNet exited 0 after the requested-duration stop. The run recorded 3,376 executions, 14 response-state paths, 5 cycles, 100.00% reported stability, 0 unique crashes and 0 unique hangs. Reset succeeded 3,406/3,406 times (median 37 ms, p95 50 ms, max 327 ms). The initial seeds and final queue both replayed 14/14 with no infrastructure failure or sanitizer finding; each set produced 11 responses and 3 no-response observations, and all targets remained alive. The no-response inputs are not classified as hangs. The 0.00% AFLNet bitmap is not source coverage. Pre-run and post-run protocol smoke passed, and the listener closed after cleanup. A first preflight attempt failed its bind-mount write-permission probe before target startup; the corrected UID/GID-aligned preflight passed and the setup failure is retained separately.

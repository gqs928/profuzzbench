# Acceptance record: #110 modbus-tk Modbus/TCP 1.1.5

## Required checks

- Official PyPI release and sdist SHA-256 match the locked source; runtime package version is verified.
- AFLNet, the custom MBAP parser and the parser regression test build; the parser handles a zero-byte testcase without exiting.
- The deterministic seed manifest validates; valid and malformed MBAP inputs are distinguished.
- The result mount is writable by the container's effective UID/GID before the target or fuzzer starts; a permission failure is classified as infrastructure setup, not a target failure. Runtime-generated seeds are placed under that writable results mount, and their hashes must match the immutable image seed manifest.
- FC03 read, FC06 write and an illegal-function exception pass against the real server before and after the campaign.
- The formal fuzzer completes the requested 1,800 mutation seconds; the timer anchor, shutdown time, exit code, stats and per-test reset log are retained.
- Initial seeds and the final queue are replayed in fresh target processes; no-response results and target liveness are classified per sample.
- Seed hashes remain unchanged and the loopback listener closes after the run.

## Scope

This is Modbus/TCP only. The fuzz target is the `modbus-tk` Python server implementation through the included TCP harness, not RTU or serial interfaces. AFLNet uses black-box response-state feedback. No Python source instrumentation or source-coverage claim is made. Protocol exceptions, EOF, timeout and target exit are separate replay outcomes.

## Formal result

See `evidence/formal/` for the timer and fuzzer counters, seed and queue replay, reset measurements, smoke checks and final listener state. This package is accepted only if every required check passes and any limitations are stated in the run summary. The first preflight attempt failed before target startup because the seed generator tried to write under `/opt/modbus`; after moving generated seeds to the results mount and confirming manifest identity, the 60-second preflight passed. Both attempts are retained.

The formal timer measured 1,800.003 seconds; AFLNet exited 0 after the requested-duration stop. The run recorded 865 executions, 14 response-state paths, 5 cycles, 100.00% reported stability, 0 unique crashes and 0 unique hangs. Reset succeeded 895/895 times (median 1,133 ms, p95 1,155 ms, max 1,184 ms). Initial seeds and final queue both replayed 14/14 with no infrastructure failures or target exits; each set produced 13 responses and 1 no-response observation, and all targets remained alive. The no-response input is not classified as a hang. The 0.00% AFLNet bitmap is not source coverage. Pre-run and post-run smoke passed, the listener closed, and the measured reset cost is a throughput limitation.

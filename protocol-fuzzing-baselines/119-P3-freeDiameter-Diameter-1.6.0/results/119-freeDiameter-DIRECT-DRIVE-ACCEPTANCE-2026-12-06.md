# freeDiameter 1.6.0 direct network drive acceptance (119)

Date: 2026-12-06

## Build and driver

Built upstream commit `5403feb543ed5e720165a4b3a3b4a365cdee28fb` in `/tmp/fd119-build` from the locked 1.6.0 source. Build tools and development packages were unpacked under `/tmp/fd119-deps`; no system package installation or Docker daemon was needed. The daemon and libfdproto/libfdcore were built with ASan and UBSan.

The driver starts an isolated freeDiameter server on loopback TCP with an ACL whitelist for the controlled peer. It sends the corpus CER and checks successful CEA, sends DWR-derived mutations through the established TCP session, checks returned DWA for the unmodified baseline requests, and closes valid sessions with DPR/DPA. The DWR Origin-State-Id is synchronized with the CER. Every exchange is a real Diameter session reaching the target daemon/state machine.

## Short check

`run-direct-network.sh results/direct-network-smoke-30s-r2 30 219`: 304 TCP sessions, 304 CEA successes, 304 DWR requests, 82 responses including 31 valid DWA, and 31 graceful DPA. Zero socket errors. Target remained alive until wrapper cleanup. Target diagnostics: 6 UBSan runtime errors on connection teardown and one LeakSanitizer report of 22,464 bytes in 52 allocations at process shutdown. These are preserved findings, not clean-pass evidence.

## New-path formal campaign

`run-direct-network.sh results/direct-network-formal-30m-2026-12-06-r2 1800 1192`: requested 1,800 seconds; driver summary: 18,705 TCP sessions, 18,705 CEA successes, 18,705 DWR requests, 5,754 responses including 1,882 valid DWA, 1,882 graceful DPA, zero socket errors. Target process remained alive through the campaign and received normal wrapper cleanup (target exit code 1).

The formal daemon log records 6 UBSan runtime errors, 8,258 `Parsing error:` records for mutated Diameter frames and one `Going to ZOMBIE state` diagnostic. At process shutdown LeakSanitizer reported 401,825 bytes in 3,145 allocations. No ASan memory-safety error was reported during the campaign. The earlier r1 formal attempt is retained separately; it triggered a heap-use-after-free in `fd_fifo_post_int` after aggressive reconnect/disconnect churn and was stopped. Do not merge r1 statistics into r2.

## Existing parser acceptance retained

The earlier in-process `fd_msg_parse_buffer` formal result remains separate: 1,806 engine seconds, 120,511,500 executions, exit 0, final corpus replay passed. It does not prove the peer state machine.

## Evidence files

- `run-direct-network.sh`, `fuzzer/diameter_tcp_mutator.py`
- Corrected short check: `results/direct-network-smoke-30s-r2/`
- Corrected formal campaign: `results/direct-network-formal-30m-2026-12-06-r2/`
- Superseded failed formal attempt with heap-use-after-free: `results/direct-network-formal-30m-2026-12-06/`
- Initial CER/CEA protocol diagnostic: `results/direct-network-smoke-30s/`

# Incomplete formal attempt — 2026-11-16

The first attempt requested 1,800 seconds in `results/formal-30m/`. Its AFLNet `fuzzer_stats` records start epoch `1794814694` and last-update epoch `1794816212`, a total of 1,518 seconds (25 minutes 18 seconds). The external command session ended before the runner wrote `end-epoch.txt`, `run-status.txt`, or `fuzzer-summary.txt`, so this attempt is incomplete and excluded from accepted results.

At the last recorded stats update, AFLNet reported 8,141 executions, 13 paths, 100% stability, 0 unique crashes, and 0 unique hangs. The saved server log contains no AddressSanitizer error. These partial data do not make the attempt a successful formal run. The detached retry under `results/formal-30m-detached-retry/` subsequently completed the full 1,800 active seconds and passed acceptance; only that retry is used for the formal result.

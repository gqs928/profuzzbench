# TiDB v8.5.8 formal recheck — 2026-12-04

## Formal fuzz run

- Entry point: `deliverables/tidb-mysql-benchmark/run.sh`; requested active time 1,800 seconds, actual 1,800 seconds; wrapper exit 0.
- AFLNet results:

```text
start_time        : 1796394944
last_update       : 1796396766
cycles_done       : 0
execs_done        : 6452
paths_total       : 309
paths_found       : 301
variable_paths    : 0
stability         : 100.00%
bitmap_cvg        : 0.00%
unique_crashes    : 0
unique_hangs      : 0
```

- Three image references were pulled from DaoCloud using the exact locked OCI digests in `source-lock.json`; `/tidb-server -V` reported v8.5.8, commit `8b857efa20363d50a8fa2ea7dd9809a85a61b115`.
- Docker events show one controlled `die`/`start` pair during the run (exit code 0, followed by successful start) through the existing readiness recovery path. The exact triggering testcase was not retained, so no cause is attributed. The formal AFLNet counters remained at 0 unique crashes and 0 unique hangs.

## Full corpus replay

- Replayed 309/309 queue files; all connected and received non-empty responses (0 empty responses).
- Connect errors: 0; send errors: 0; receive resets after a complete response: 3; response packets: 6688; response bytes: 342343.
- The 43 bounded idle reads and 263 peer closes are recorded per sample in `queue-replay.json`. Each of the 3 resets followed a complete 50-byte MySQL ERR packet.

## Historical hang candidates

- Replayed both historical candidates three times each (6 total trials) against the fresh locked TiDB runtime. Every trial returned two complete MySQL ERR packets (122 bytes) without connect, send, or receive errors; the server kept the persistent connection open awaiting a subsequent command.
- The 350 ms idle marker is therefore an expected wait after a completed MySQL error response, not a persistent server hang. This interpretation keeps the original AFLNet counters visible and records why the historical candidates do not fail service health.
- After corpus replay and all six candidate trials, `SELECT 1` passed with no SQL error. The replay containers had restart count 0.

## Cleanup

- Removed the three profile containers, the three canonical image tags, and the three DaoCloud image references after evidence capture. `cleanup-after-replay.txt` records command output; the pre-existing Ubuntu 24.04 build image remains.

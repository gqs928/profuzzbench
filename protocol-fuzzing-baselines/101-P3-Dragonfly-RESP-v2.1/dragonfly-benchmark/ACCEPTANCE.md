# #101 Dragonfly Redis/RESP baseline acceptance

## Version and scope

The target is Dragonfly **v2.1**, the release marked Latest by the official release page when checked on 2026-11-18. The pinned source commit is `1bfc6b18e0e48a9a98c730c25c6c8e788eaf2d85`; the recursive Helio dependency is pinned separately in `source/SOURCE-README.md` and the build lock. The formal executable is the upstream `USE_AFL` persistent-mode adapter built with AFL++ instrumentation and ASan. It accepts one RESP byte stream per testcase, starts a fresh Dragonfly server instance, and binds only to container loopback. Docker networking is disabled and persistence is off.

The profile covers RESP2/RESP3 parser, command-dispatch, and reply paths reachable through the upstream adapter. It does not represent cluster, TLS, replication, or multi-client concurrency coverage. A companion normal-server executable from the same source is used only for protocol smoke because the upstream AFL adapter intentionally exits outside `afl-fuzz`.

## Formal campaign

The AFL++ campaign was continued in place from the same output directory across four recorded segments. `run_time` in the final AFL++ stats is **1,823 seconds**; the segment log totals reconcile to 481 + 970 + 252 + 120 seconds. The per-segment `execs_done` values are 6,796, 17,182, 8,783, and 7,609 (40,370 when summed across these four invocations).

| Segment | AFL log runtime | `execs_done` | Queue count at end | Stability | Bitmap feedback |
|---|---:|---:|---:|---:|---:|
| 1 | 481 s | 6,796 | 188 | 55.52% | 1.33% |
| 2 | 970 s | 17,182 | 413 | 46.65% | 1.64% |
| 3 | 252 s | 8,783 | 468 | 40.10% | 1.50% |
| 4 | 120 s | 7,609 | 502 | 39.21% | 1.49% |

The final AFL++ stats report `run_time=1823`, `cycles_done=0`, `corpus_count=502`, `corpus_variable=502`, `stability=39.21%`, `bitmap_cvg=1.49%`, `saved_crashes=0`, and `saved_hangs=0`. All 502 final queue entries replayed in fresh target processes with zero replay failures; the crash directory contained zero entries. Post-campaign smoke passed RESP2 PING, SET/GET and RESP3 HELLO 3.

## Interpretation and limits

This meets the requested elapsed-time baseline, but it is **exploratory and unstable**, not a stable-coverage result: AFL++ reported every final corpus item variable, stability was 39.21%, and the first queue cycle was not completed. The campaign shows no saved crash or hang and replay succeeded, but these observations do not establish deterministic coverage or absence of defects. The cause of the instrumentation variability has not been proven; do not attribute it to a specific Dragonfly thread or code path without a separate investigation. `bitmap_cvg` is AFL++ native edge feedback for the instrumented executable, not source-line coverage.

## Evidence and package checks

`evidence/formal/` retains the four AFL logs, per-segment and final stats, the final 502-case queue replay, empty crash replay, smoke JSON and logs, target executable, seed manifest, build lock, and shared-library records. `BUILD-SHA256SUMS` covers the target and critical build/profile files; `source/SHA256SUMS` covers the pinned source archives; `seeds/SHA256SUMS` covers all initial seed files. The ZIP has an adjacent `.sha256` file. The central automation lessons are recorded only in the aggregate `基准化经验库.md`, outside this individual protocol package.

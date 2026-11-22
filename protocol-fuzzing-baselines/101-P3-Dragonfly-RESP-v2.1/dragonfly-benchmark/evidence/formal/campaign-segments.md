# Dragonfly #101 resumable AFL++ campaign record

The formal run resumed the same AFL++ output directory, preserving the evolving queue. Per-segment durations come from each AFL++ log's final `Statistics` line; final cumulative duration is cross-checked against the final `fuzzer_stats` `run_time` field.

| Segment | Log | AFL runtime | `execs_done` | Final queue |
|---|---|---:|---:|---:|
| 1 | `afl-fuzz.log` | 481 s | 6,796 | 188 |
| 2 | `afl-fuzz-resume-01.log` | 970 s | 17,182 | 413 |
| 3 | `afl-fuzz-resume-02.log` | 252 s | 8,783 | 468 |
| 4 | `afl-fuzz-resume-03.log` | 120 s | 7,609 | 502 |

The segment runtimes sum to 1,823 seconds, matching the final `fuzzer_stats` value. Intermediate `fuzzer_stats` snapshots and each resume log are retained because resume invocations rewrite live statistics. Queue recalibration time before each resumed mutation phase is not added to the AFL fuzz runtime. The first queue cycle was still incomplete when the 1,823-second cumulative runtime was reached.

The official Dragonfly release page was rechecked on 2026-11-18 and marks v2.1 as Latest. The exact release commit and recursive submodule lock are recorded in the target build metadata.

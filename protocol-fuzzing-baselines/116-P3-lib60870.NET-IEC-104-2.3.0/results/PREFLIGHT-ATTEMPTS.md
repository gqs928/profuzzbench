# Preflight attempts

## Attempt 1 — instrumented assembly used by standalone replay

The build completed, but initial seed replay aborted immediately with `System.AccessViolationException` in the instrumented executable's `Program.Main`. Replaying each seed in a fresh process reproduced the same harness-level failure before any seed-specific result; no formal fuzz time was started. The initial replay log is retained in `preflight-attempt-01-instrumented-replay-failed/`. The profile now keeps a second, uninstrumented publish output for seed and queue replay, while AFL++ uses the SharpFuzz-instrumented copy. This preserves the same parser code and target behavior without invoking instrumentation outside its AFL++ driver.

## Attempt 2 — AFL++ executable instrumentation check

All 81 initial seeds replayed successfully with the separate uninstrumented assembly. AFL++ then stopped before mutation because it checks the `dotnet` host executable for native instrumentation; SharpFuzz documents that its managed launcher needs `AFL_SKIP_BIN_CHECK=1`. No campaign time was consumed. The complete attempt is retained under `preflight-attempt-02-afl-instrumentation-check/`. The runner now sets the documented environment variable and uses SharpFuzz's `Fuzzer.OutOfProcess.Run` path, while preserving the uninstrumented assembly for replay.

## Attempt 3 — harness assembly instrumented along with the library

The uninstrumented replay again passed all 81 seeds. With `AFL_SKIP_BIN_CHECK=1`, AFL++ reached its forkserver but the managed target exited before receiving input. The failed run is retained in `preflight-attempt-03-forkserver-startup-crash/`. Review of SharpFuzz's official AFL script showed that it excludes the harness executable itself from instrumentation and instruments only its target dependencies. The profile now instruments the pinned `lib60870.dll` while leaving the `FuzzTarget.dll` launcher untouched.

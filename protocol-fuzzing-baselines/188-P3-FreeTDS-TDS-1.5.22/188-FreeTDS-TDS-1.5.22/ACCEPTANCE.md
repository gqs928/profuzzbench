# Acceptance: FreeTDS 1.5.22

## Result

- Formal campaign: completed normally in 1,852 seconds with exit code 0; `cov=933` / `ft=2543`; final libFuzzer counter reports 22 OOM events, no timeout or ordinary crash.
- Frozen corpus: 992 files; replay executed 1,021 inputs and exited 0 with no new corpus entries. Duplicate bytes account for the difference between file and execution counts.
- Post-run smoke: PASS, exit code 0.
- Findings: 24 unique OOM sample files are retained in `results/oom-samples/`. Direct replay produced 12 `libFuzzer: out-of-memory` exits and 12 exit-code-0 runs. The 22 formal event counter and the 24 retained unique artifacts are separate measurements; all samples and replay logs are included.

## Scope

The harness exercises the upstream token parser in process and initializes the connection iconv state before parsing. This is not a live SQL Server, login/session, TLS, or network transport benchmark.

The final run uses libFuzzer fork mode with `allocator_may_return_null=1`; report OOM counts as observed findings, not as a crash-free result. Logs and frozen corpus are in `results/188-freetds/`.

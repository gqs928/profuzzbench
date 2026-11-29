# Acceptance: FreeRDP RDP 3.33.1

## Target and scope

The profile pins FreeRDP 3.33.1 at commit `a3012061a198d5eb6eb2a0aed822cacf6f859e57`. It builds upstream `TestFuzzCoreClient` with Clang 21, libFuzzer, ASan, and UBSan. The target exercises client-side RDP core, fast-path, update, security, and MCS parsing in process. It does not include a live server, transport, authentication exchange, or desktop session.

The source lock records both the official release archive SHA-256 (`4431bbf04d370545cfe2924b9d9f116b95c90c64ff156b2550bbaf82d34e7124`) and the local codeload archive SHA-256 (`6b6da1e7217f924b033da6896e70eb4c4a447c3900d03c0d10179062f0a7d495`). The upstream harness initialized a client context using `sizeof(rdpContext)`, which did not reach the parser. The retained local patch changes this to `sizeof(rdpClientContext)`; the source archive itself is unmodified.

## Formal run

The formal campaign ran for 1,801 seconds and exited 0.

| Metric | Result |
|---|---:|
| Executions | 152,371 |
| Mean throughput | 84 exec/s |
| Final engine feedback | `cov=9279`, `ft=14274` |
| Newly added units | 1,534 |
| Peak RSS | 317 MiB |
| Final corpus | 808 files, 23,010 bytes |
| Crash artifacts | 0 |

The accepted final corpus is `results/final-corpus-accepted-2026-11-27/`. A `-runs=0` replay completed 818 runs and exited 0 with `cov=9277` / `ft=14153`. The 100-run post-check exited 0 with `cov=6625` / `ft=7300`. These are libFuzzer feedback counters, not source-line coverage. No ASan or UBSan diagnostic was found in the formal log, final replay, or smoke log.

## Evidence

- `results/formal-run.log`
- `results/final-corpus-replay-accepted-2026-11-27.log`
- `results/post-run-smoke.log`
- `results/final-corpus-accepted-2026-11-27/`
- `seeds/`

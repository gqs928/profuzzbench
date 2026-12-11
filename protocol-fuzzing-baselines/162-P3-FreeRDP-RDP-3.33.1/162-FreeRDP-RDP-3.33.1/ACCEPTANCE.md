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

The accepted final corpus is `results/final-corpus-accepted-2026-11-27/`. A `-runs=0` replay completed 818 runs and exited 0 with `cov=9277` / `ft=14153`. The prior 100-run post-check exited 0 with `cov=6625` / `ft=7300`; its old `results/post-run-smoke.log` was replaced during the direct-entry check. A new 100-run in-process recheck is recorded in `results/inprocess-smoke-recheck-20261208.log`. These are libFuzzer feedback counters, not source-line coverage. No ASan or UBSan diagnostic was found in the formal log or final replay.

## Direct TCP entry added 2026-12-08

The unified entry now sends each fuzz input over a persistent controlled loopback TCP connection. A test-only length envelope preserves the fuzz input boundary and is stripped before the bytes reach the FreeRDP client parser calls. The direct-TCP 100-run smoke completed with exit 0, 100 executions, 100 received packets, one TCP connection, and zero transport errors (`results/direct-tcp-smoke-100-20261208.log`).

The direct-TCP formal campaign completed in 1,801 seconds with exit 0. It executed 136,654 inputs; all 136,654 were received over one loopback TCP connection with zero transport errors. Final feedback was `cov=9297`, `ft=14323`; 1,422 units were added and peak RSS was 258 MiB. No crash, timeout, ASan, or UBSan finding was recorded in the campaign. The final corpus had 750 files; direct-TCP replay completed 760 runs, 760 received packets, zero transport errors, and exit 0 (`results/direct-tcp-formal-30m-20261208/corpus-replay.log`).

The 2026-11-27 formal campaign above used the prior in-process path and remains evidence for that scope only. This profile still does not claim a full RDP server handshake or desktop session.

## Evidence

- `results/formal-run.log`
- `results/final-corpus-replay-accepted-2026-11-27.log`
- `results/post-run-smoke.log`
- `results/final-corpus-accepted-2026-11-27/`
- `seeds/`

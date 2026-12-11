# Acceptance: rdesktop RDP 1.9.0 MCS Connect-Response

## Target and scope

The profile pins rdesktop 1.9.0 at commit `50f607ee610bf34e03540e6c04c5b102a49b2ed5`. The harness calls upstream `mcs_recv_connect_response` with mutated MCS BER bytes received over a controlled loopback TCP connection. This covers direct TCP delivery into the MCS BER Connect-Response parser; it does not cover a live RDP server, TLS, CredSSP, negotiation, or a desktop session.

The target was built with Clang 21, libFuzzer, ASan, and UBSan. Three deterministic BER seeds are recorded in `seeds/`.

## Direct TCP entry added 2026-12-08

The unified `run.sh` now enables a controlled loopback TCP peer. The peer sends each mutated BER response over a persistent TCP connection; a test-only length envelope preserves input boundaries and is removed in `iso_recv` before the original bytes enter `mcs_recv_connect_response`. A 5-second short run completed 237,839 executions with 237,839 received MCS packets, one TCP connection, zero transport errors, and exit 0 (`results/direct-tcp-short-r2-20261208/run.log`).

The first direct-TCP formal attempt is retained in `results/direct-tcp-formal-30m-20261208/`. It ended early at 6,711 executions with an abort in the harness's per-input socket setup; its captured input replayed once successfully. That failed attempt is not acceptance evidence. The corrected persistent-connection direct-TCP formal campaign completed in 1,801 seconds with exit 0. It executed 67,049,907 inputs; all 67,049,907 were received by `iso_recv` and passed to the MCS response parser over one loopback TCP connection, with zero transport errors. Final feedback was `cov=198`, `ft=456`; 223 corpus units were added, peak RSS was 112 MiB, and no crash or timeout artifact was produced. The 42-file final corpus replay completed 43 runs with 43 received MCS packets, zero transport errors, and exit 0 (`results/direct-tcp-formal-30m-r2-20261208/corpus-replay.log`).

The persistent-connection implementation passed the short test, formal campaign, and final corpus replay. The earlier 2026-11-27 parser-only formal run below remains valid for its stated in-process scope and is not counted as evidence for this direct transport path.

## Formal run

The formal campaign completed in 1,801 seconds and exited 0.

| Metric | Result |
|---|---:|
| Executions | 486,380,229 |
| Mean throughput | 270,061 exec/s |
| Final engine feedback | `cov=181`, `ft=440` |
| Newly added units | 163 |
| Final corpus | 43 files, 613 bytes |
| Peak RSS | 508 MiB |
| Crash artifacts | 0 |

The accepted final corpus is `results/final-corpus-accepted-2026-11-27/`. A `-runs=0` replay loaded all 43 files, completed 44 runs, reported `cov=181` / `ft=439`, and exited 0. A 100-run post-run smoke exited 0 with `cov=179` / `ft=309`. Replay feedback can differ from the final campaign counter because the engine counters are per-process feedback, not source-line coverage.

An initial replay command omitted `-runs=0` and therefore entered mutation mode. Its output is not used as acceptance evidence; only the accepted corpus and `final-corpus-replay-accepted-2026-11-27.log` are authoritative.

## Evidence

- `results/formal-run.log`
- `results/final-corpus-replay-accepted-2026-11-27.log`
- `results/post-run-smoke.log`
- `results/final-corpus-accepted-2026-11-27/`
- `seeds/`

# Acceptance: rdesktop RDP 1.9.0 MCS Connect-Response

## Target and scope

The profile pins rdesktop 1.9.0 at commit `50f607ee610bf34e03540e6c04c5b102a49b2ed5`. The harness calls upstream `mcs_recv_connect_response` directly with a bounded synthetic ISO receive stream. This measures the MCS BER Connect-Response parser only; it does not cover TCP, TLS, CredSSP, negotiation, or desktop session behavior.

The target was built with Clang 21, libFuzzer, ASan, and UBSan. Three deterministic BER seeds are recorded in `seeds/`.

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

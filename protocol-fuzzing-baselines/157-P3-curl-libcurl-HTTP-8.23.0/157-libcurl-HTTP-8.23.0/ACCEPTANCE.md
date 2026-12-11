# Acceptance: libcurl HTTP 8.23.0

- **Source:** curl/libcurl 8.23.0 archive SHA-256 `8dadd7d2536a314f982ad05a651b713f426bf7d02cc2c76cffb9796f2218e6c5`; detached signature verified with key fingerprint `27EDEAF22F3ABCEB50DB9A125CC908FDB71E12C2`.
- **Target and scope:** custom libcurl cleartext HTTP client harness with a one-request loopback peer. Exercises response parsing; no TLS, external service, or multi-session state.
- **Tooling:** Clang 21, libFuzzer, ASan, and UBSan.
- **Formal run:** 1,801 seconds; 3,094,147 executions (1,718 exec/s); final `cov=10934`, `ft=22046`; 9,000 new corpus units; peak RSS 564 MiB. Evidence: `results/formal/run.log`.
- **Corpus and smoke:** final corpus replay completed 1,494 executions; post-run smoke completed 100 runs. No crash or sanitizer finding. Evidence: `results/final-corpus-replay/run.log` and `results/postrun-smoke/run.log`.
- **Preflight:** 60-second run completed 136,499 executions, `cov=10714`, `ft=16064`, and 1,333 new units; no sanitizer finding.
- **Containers/images:** none created; Docker daemon unavailable.

## Direct entry recheck (2026-12-08)

The unified target entry was rerun for 5 seconds and exited 0: 9,856 executions, `cov=10266`, `ft=13225`, 314 new units, peak RSS 297 MiB. The per-input loopback HTTP peer and response parser are the same harness used by the existing 1,801-second formal run and 1,494-input final replay; no formal campaign was repeated. Evidence: `results/direct-entry-preflight-5s-20261208/`.

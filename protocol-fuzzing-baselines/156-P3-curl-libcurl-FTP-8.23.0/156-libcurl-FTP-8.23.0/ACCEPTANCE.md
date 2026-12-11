# Acceptance: libcurl FTP 8.23.0

- **Source:** curl/libcurl 8.23.0 archive SHA-256 `8dadd7d2536a314f982ad05a651b713f426bf7d02cc2c76cffb9796f2218e6c5`; detached signature verified with key fingerprint `27EDEAF22F3ABCEB50DB9A125CC908FDB71E12C2`.
- **Target and scope:** custom libcurl FTP client harness using a scripted per-input loopback peer. Exercises control replies and passive data transfer; no external service, TLS, or multi-session state.
- **Tooling:** Clang 21, libFuzzer, ASan, and UBSan.
- **Formal run:** 1,801 seconds; 25,509 executions (14 exec/s); final `cov=8768`, `ft=13908`; 238 new corpus units; peak RSS 264 MiB. Evidence: `results/formal/run.log`.
- **Corpus and smoke:** final corpus replay completed 107 executions; post-run smoke completed 100 runs. No crash or sanitizer finding. Evidence: `results/final-corpus-replay/run.log` and `results/postrun-smoke/run.log`.
- **Preflight:** 60-second run completed 928 executions, `cov=8756`, `ft=13408`, and 54 new units; no sanitizer finding.
- **Containers/images:** none created; Docker daemon unavailable.

## Direct entry recheck (2026-12-08)

The unified target entry was rerun for 5 seconds and exited 0: 60 executions, `cov=8694`, `ft=9803`, 20 new units, peak RSS 58 MiB. The scripted per-input FTP peer is unchanged from the existing 1,801-second formal profile, so that formal run and 107-input final replay remain applicable; no formal campaign was repeated. Evidence: `results/direct-entry-preflight-5s-20261208/`.

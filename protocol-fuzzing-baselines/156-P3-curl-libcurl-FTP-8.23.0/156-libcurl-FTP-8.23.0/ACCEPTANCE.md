# Acceptance: libcurl FTP 8.23.0

- **Source:** curl/libcurl 8.23.0 archive SHA-256 `8dadd7d2536a314f982ad05a651b713f426bf7d02cc2c76cffb9796f2218e6c5`; detached signature verified with key fingerprint `27EDEAF22F3ABCEB50DB9A125CC908FDB71E12C2`.
- **Target and scope:** custom libcurl FTP client harness using a scripted per-input loopback peer. Exercises control replies and passive data transfer; no external service, TLS, or multi-session state.
- **Tooling:** Clang 21, libFuzzer, ASan, and UBSan.
- **Formal run:** 1,801 seconds; 25,509 executions (14 exec/s); final `cov=8768`, `ft=13908`; 238 new corpus units; peak RSS 264 MiB. Evidence: `results/formal/run.log`.
- **Corpus and smoke:** final corpus replay completed 107 executions; post-run smoke completed 100 runs. No crash or sanitizer finding. Evidence: `results/final-corpus-replay/run.log` and `results/postrun-smoke/run.log`.
- **Preflight:** 60-second run completed 928 executions, `cov=8756`, `ft=13408`, and 54 new units; no sanitizer finding.
- **Containers/images:** none created; Docker daemon unavailable.

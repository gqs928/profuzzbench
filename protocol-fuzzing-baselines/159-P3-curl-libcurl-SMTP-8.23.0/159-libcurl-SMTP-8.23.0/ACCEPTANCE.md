# Acceptance: libcurl SMTP 8.23.0

- **Source:** curl/libcurl 8.23.0 archive SHA-256 `8dadd7d2536a314f982ad05a651b713f426bf7d02cc2c76cffb9796f2218e6c5`; detached signature verified with key fingerprint `27EDEAF22F3ABCEB50DB9A125CC908FDB71E12C2`.
- **Target and scope:** custom libcurl SMTP client harness with a scripted ESMTP loopback peer. Exercises greeting, envelope, DATA, and reply handling; no external service, TLS, or multi-session state.
- **Tooling:** Clang 21, libFuzzer, ASan, and UBSan.
- **Formal run:** 1,802 seconds; 12,464 executions (6 exec/s); final `cov=9505`, `ft=15321`; 284 new corpus units; peak RSS 334 MiB. Evidence: `results/formal/run.log`.
- **Corpus and smoke:** final corpus replay completed 148 executions; post-run smoke completed 100 runs. No crash or sanitizer finding. Evidence: `results/final-corpus-replay/run.log` and `results/postrun-smoke/run.log`.
- **Preflight:** 60-second run completed 486 executions, `cov=9421`, `ft=13777`, and 65 new units; no sanitizer finding.
- **Containers/images:** none created; Docker daemon unavailable.

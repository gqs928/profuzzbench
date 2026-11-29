# Acceptance: curl/libcurl IMAP 8.23.0

Version and source archive are verified in `source-lock.json`; the signed upstream archive SHA-256 is `8dadd7d2536a314f982ad05a651b713f426bf7d02cc2c76cffb9796f2218e6c5`.

The Clang 21 libFuzzer + ASan/UBSan formal round ran 1,801 seconds and completed 20,236 executions. Final feedback was `cov=8767`, `ft=14589`, 223 added corpus units, and 139 MiB peak RSS. The frozen final corpus contains 111 files; all 112 replay units passed. The post-run smoke completed 100 executions. No crash or sanitizer diagnostic was observed.

The harness exercises libcurl's IMAP client against a per-input loopback peer. It does not cover TLS, an external IMAP service, or state across connections. Reproduce with `fuzz/build.sh`, `fuzz/run-formal.sh`, and `fuzz/run-replay.sh`.

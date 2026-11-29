# Acceptance: curl/libcurl POP3 8.23.0

Version and source archive are verified in `source-lock.json`; the signed upstream archive SHA-256 is `8dadd7d2536a314f982ad05a651b713f426bf7d02cc2c76cffb9796f2218e6c5`.

The Clang 21 libFuzzer + ASan/UBSan formal round ran 1,801 seconds and completed 19,295 executions. Final feedback was `cov=9331`, `ft=17708`, 372 added corpus units, and 136 MiB peak RSS. The frozen final corpus contains 183 files; all 184 replay units passed. The post-run smoke completed 100 executions. No crash or sanitizer diagnostic was observed.

The harness exercises libcurl's POP3 client against a per-input loopback peer. It does not cover TLS, an external POP3 service, or state across connections. Reproduce with `fuzz/build.sh`, `fuzz/run-formal.sh`, and `fuzz/run-replay.sh`.

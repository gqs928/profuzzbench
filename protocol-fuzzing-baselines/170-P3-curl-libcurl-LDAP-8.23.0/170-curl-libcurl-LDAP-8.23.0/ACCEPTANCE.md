# Acceptance: curl/libcurl LDAP 8.23.0

Version and source archive are verified in `source-lock.json`; the signed upstream archive SHA-256 is `8dadd7d2536a314f982ad05a651b713f426bf7d02cc2c76cffb9796f2218e6c5`. The LDAP client uses the system OpenLDAP runtime, which is not instrumented; the libcurl source is instrumented.

The clean Clang 21 libFuzzer + ASan/UBSan formal rerun is preserved in `results/formal-clean-rerun-20261128/`. It ran for 1,802 seconds, executed 31,803 inputs, added 34 corpus units, peaked at 384 MiB RSS, and exited 0 without a timeout or sanitizer finding. Its frozen 19-file corpus completed replay (20 executions, including libFuzzer initialization) with exit 0; the separate 100-run post-run smoke also exited 0. The earlier timeout run remains in the results history and is superseded for acceptance by this clean rerun.

The harness covers libcurl LDAP Bind and SearchResult handling against a loopback peer; OpenLDAP internals, TLS, external servers, and cross-connection state are out of scope.

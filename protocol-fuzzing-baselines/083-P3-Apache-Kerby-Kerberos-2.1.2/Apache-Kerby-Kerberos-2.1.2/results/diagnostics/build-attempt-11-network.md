# Kerby image build attempt 11 — test-only artifact transfer failure

The cached source compile completed successfully. The subsequent `dependency:build-classpath` step failed while resolving the 9,223,908-byte `net.bytebuddy:byte-buddy:1.18.3` test-scoped artifact; the transfer ended after 5,554,095 bytes. This test dependency is not used by the benchmark harness. The failure was external artifact transport, not a Kerby source or harness compile error. The full Docker/Maven output is in `results/build-attempt-11.log`.

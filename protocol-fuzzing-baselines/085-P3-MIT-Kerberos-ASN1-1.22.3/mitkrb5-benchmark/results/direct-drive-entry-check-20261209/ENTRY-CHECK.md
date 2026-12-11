# 085 MIT Kerberos unified-entry check (2026-12-09)

- Entry: `mitkrb5-benchmark/run.sh OUTDIR 3 85`
- Target: the locked MIT Kerberos 1.22.3 `fuzz_asn` libFuzzer harness, which invokes the upstream ASN.1 routines in-process.
- Result: wrapper exit 0; libFuzzer completed 74,950 executions in 4 seconds, `cov=1306`, `ft=2640`, 532 new units, peak RSS 495 MiB.
- Artifacts: no crash, timeout, sanitizer, or runtime-error diagnostic was emitted; output corpus and complete fuzzer log are retained in this directory.
- Reuse: the existing accepted 1,801-second formal run exercises this same binary/harness and ASN.1 target path. The short check verifies the newly added wrapper and seed/output forwarding; it does not claim KDC/network-service coverage.
- Limitation: this target is an ASN.1 parser/encoder profile, not a Kerberos network service. The run confirms protocol-format ASN.1 inputs reach the target routines, not a full Kerberos exchange.

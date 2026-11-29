# Acceptance: SNMP++ 4.0.2 client

## Locked implementation and scope

- Official SNMP++ 4.0.2 source archive from Agent++ (published 2026-10-21); SHA-256 and archive signature/metadata are in `source-lock.json`.
- The profile drives the SNMP++ synchronous SNMPv2c GET client over loopback UDP. A fresh mock agent receives the real request and sends a matching response whose BER fields are mutated by the testcase. It does not exercise SNMPv1/v3, MIB loading, application-level manager behavior, or remote networks.
- SNMPv3 is disabled at build time because this profile tests the SNMPv2c manager path; the SNMP++ library and harness use Clang ASan/libFuzzer instrumentation.

## Required gates

- 60-second preflight completes without sanitizer failure and shows execution inside the SNMP++ response decoder.
- Formal campaign reaches the configured 1,800-second deadline and exits cleanly; preserve libFuzzer counters and all artifacts.
- Replay every frozen final corpus file in a fresh fuzzer process; run 100 post-campaign smoke inputs.
- Package source archive, lock and checksums, harness, build/run scripts, full logs, corpus and replay tally. Do not interpret `cov`/`ft` as line coverage.

## Results

- Formal campaign completed in 1,801 seconds with 18,609 executions, 669 new corpus units, and 254 MiB peak RSS; the run log contains no sanitizer finding.
- Fresh-process replay passed 428/428 frozen corpus inputs.
- The 100-run post-campaign smoke completed without a sanitizer finding.

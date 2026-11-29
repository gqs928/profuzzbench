# Acceptance: SNMP4J 3.13.2 client

## Locked implementation and scope

- Official SNMP4J 3.13.2 binary and sources JARs from Maven Central; SHA-256 values are in `source-lock.json`.
- The harness drives the synchronous SNMPv2c GET manager API over loopback UDP. A per-input mock agent receives the request and returns a response retaining the request-id and community while testcase bytes mutate the response. This does not cover SNMPv1/v3, MIB/application workflows, or remote transports.
- The target is Java bytecode instrumented by Jazzer. Jazzer's `cov`/`ft` counters are not source-line coverage.

## Required gates

- 60-second preflight reaches the SNMP4J response decoder with no Jazzer finding or unresolved worker.
- Formal campaign reaches 1,800 seconds and exits cleanly.
- Replay every frozen final corpus input in a fresh JVM; run 100 post-campaign smoke inputs.
- Package binary and source JARs, harness, compiler and fuzzer tool locks, scripts, logs, corpus, replay tally and final SHA-256.

## Results

- Formal Jazzer campaign completed in 1,801 seconds with 48,183 executions; final sanitizer feedback was `cov=1190` / `ft=2675` and the log contains no finding.
- Fresh-JVM replay passed 361/361 final corpus inputs.
- The 100-run post-campaign smoke completed without a Jazzer finding.

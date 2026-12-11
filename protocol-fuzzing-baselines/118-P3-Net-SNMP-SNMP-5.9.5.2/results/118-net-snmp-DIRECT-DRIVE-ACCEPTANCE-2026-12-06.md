# Net-SNMP 5.9.5.2 direct network drive acceptance (118)

Date: 2026-12-06

## Driver and target

The new UDP driver starts the installed `snmpd` with an isolated temporary configuration bound only to `127.0.0.1`, allows the `public` community from loopback, verifies readiness with an SNMPv2c Get, then sends deterministic corpus-derived byte mutations over UDP. Every twentieth packet is the unmodified `v2c-get.ber` seed to continuously verify valid protocol transactions. The target reports version 5.9.5.2; Debian package versions are `snmpd 5.9.5.2+dfsg-2.1+b1` and `libsnmp45 5.9.5.2+dfsg-2.1+b1`.

This path exercises the running agent and its UDP request processing. It complements the existing instrumented `snmp_parse()` formal run; it does not replace or rewrite that parser result. The installed system package is not sanitizer or coverage instrumented, so this network campaign has no sanitizer or coverage claim.

## Short check

Command: `run-direct-network.sh results/direct-network-smoke-30s 30 118`. The readiness probe returned the system description. In 30 seconds the driver sent 828 UDP packets, received 85 responses including 42 valid baseline responses, observed 743 timeouts and zero socket errors. `snmpd.log` confirms packet receipt and malformed-PDU handling. Both target and driver cleaned up after the run.

## New-path formal campaign

Command: `run-direct-network.sh results/direct-network-formal-30m-2026-12-06 1800 118`. The configured campaign duration was 1,800 seconds; seed 118. The driver sent 50,592 packets, received 6,001 responses including 2,530 valid baseline responses, recorded 44,591 receive timeouts, and had zero socket errors. The agent remained alive through the run and exited on the wrapper's normal cleanup. `snmpd.log` contains 52,952 lines, including 1,443 `Bad PDU type received` diagnostics from malformed inputs and the expected shutdown message. No segmentation fault, fatal error, OOM, ASan, or UBSan diagnostic was found in the log. The absence of sanitizer findings is not sanitizer evidence because this package was not instrumented.

## Existing parser acceptance retained

The earlier `snmp_parse()` formal campaign remains a separate result: 1,836 engine seconds, 182,777,616 executions, exit 0, and final corpus replay passed. Its scope is in-process PDU parsing, not agent UDP transactions.

## Files

- Driver: `run-direct-network.sh`, `fuzzer/snmp_udp_mutator.py`
- Short evidence: `results/direct-network-smoke-30s/`
- Formal evidence: `results/direct-network-formal-30m-2026-12-06/`
- Existing parser evidence and full source/package lock: this benchmark directory

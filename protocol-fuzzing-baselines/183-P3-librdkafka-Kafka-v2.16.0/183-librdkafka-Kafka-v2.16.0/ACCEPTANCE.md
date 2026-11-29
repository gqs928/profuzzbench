# Acceptance: librdkafka 2.16.0

## Result

- Formal campaign: PASS, 1,801 seconds, 24,754 executions, `cov=4106` / `ft=8772`, 231 new corpus units, peak RSS 368 MiB.
- Frozen corpus replay: PASS, 212/212 inputs.
- Post-run smoke: PASS, 100 runs.
- Findings: no crash, timeout, or sanitizer finding recorded.

## Target and scope

The harness builds the official librdkafka 2.16.0 source with Clang SanitizerCoverage and AddressSanitizer. It drives the real producer and consumer client APIs against the upstream in-process mock cluster, exercising Kafka request encoding, broker response handling, metadata, group coordination, and message processing. TLS/SASL, transactions, and external broker deployment are excluded.

## Reproduction

Run `./build.sh`, then `./run-campaign.sh 1800 formal-LABEL`, followed by `./run-replay.sh formal-LABEL`. The pinned source archive and digest are in `source-lock.json`; campaign and replay logs are under `results/formal-20261128/`.

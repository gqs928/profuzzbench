# Acceptance: go-zookeeper v1.0.4

## Result

- Formal campaign: PASS, 1,800.134 seconds, 8,610,119 executions, 3 new interesting inputs (6 total interesting inputs reported by Go).
- Frozen corpus replay: PASS, 6 entries (3 persisted Go fuzz-cache inputs plus 3 deterministic seeds embedded in `FuzzDecodeReply`).
- Post-run smoke: PASS, 100 deterministic decoder calls.
- Findings: no crash or timeout recorded.

## Target and scope

The harness calls the production Jute `decodePacket` decoder for reply-header and watcher-event structures. It uses Go's native coverage-guided fuzzing; Go does not report libFuzzer `cov`/`ft` counters here. This is a decoder baseline only. It does not cover a live ZooKeeper server, client session transitions, quorum, TLS, or network transport.

## Reproduction

Build with `GO=/path/to/go build.sh`, then run `GO=/path/to/go run-campaign.sh 1800 formal-LABEL`. Replay and run the post-smoke with `GO=/path/to/go run-replay.sh formal-LABEL`. The exact upstream archive digest is in `source-lock.json`; raw campaign logs and replay output are under `results/formal-20261128/`.

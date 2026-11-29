# Acceptance: BIRD 2.17.1 OSPFv2 authentication

## Result

- Formal fuzzer: PASS, 1,801 seconds, 1,588,116,226 executions, `cov=17` / `ft=18`, 22 new corpus units, peak RSS 146 MiB.
- Frozen final corpus replay: PASS, 13/13 inputs.
- Post-run smoke: PASS, 100 runs.
- Findings: no crash or sanitizer finding recorded.

The fuzzer completed its full timed run and reported `DONE`. Its wrapper returned 126 during final-corpus copying, so the 13 files were frozen manually from the campaign corpus and replayed successfully. A separate 1-second wrapper run completed with exit 0 and confirmed the packaging step.

## Target and scope

The target is the unchanged `ospf_pkt_checkauth2` function from the pinned BIRD 2.17.1 source archive. It exercises OSPFv2 authentication method selection, simple-password checks, key lookup, cryptographic trailer bounds, and sequence handling. The harness uses fixed interface state, one deterministic key, and stubbed password/MAC helpers; cryptographic implementation, packet checksum, raw-IP receive, and neighbor state machine are excluded. The host does not grant `CAP_NET_RAW`.

## Reproduction

Run `./build.sh`, then `./run-campaign.sh 1800 formal-LABEL`, followed by `./run-replay.sh formal-LABEL`. The source archive digest and target function are in `source-lock.json`; campaign and replay artifacts are under `results/formal-20261128/`.

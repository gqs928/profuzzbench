# Acceptance: FRRouting 10.7.1 OSPFv2

## Result

- Formal campaign: PASS, 1,801 seconds, 1,188,220,892 executions, `cov=45` / `ft=96`, 347 new corpus units, peak RSS 634 MiB.
- Frozen corpus replay: PASS, 65/65 inputs.
- Post-run smoke: PASS, 100 runs.
- Findings: no crash, timeout, or sanitizer finding recorded.

## Target and scope

The profile extracts unchanged FRR OSPF packet and LSA validation functions from the official 10.7.1 source archive. It covers packet type/length/authentication-trailer bounds, LSA sequence and sizing checks, and Router-LSA link blocks. It does not run `ospfd`, exercise raw-IP receive, or cover the neighbor state machine. The host does not grant `CAP_NET_RAW`.

## Reproduction

Run `./build.sh`, then `./run-campaign.sh 1800 formal-LABEL`, followed by `./run-replay.sh formal-LABEL`. The exact source archive digest and extracted source path are in `source-lock.json`; logs are under `results/formal-20261128/`.

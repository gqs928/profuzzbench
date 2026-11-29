# Acceptance: OpenBSD ospfd 8.0

## Result

- Formal campaign: PASS, 1,801 seconds, 2,117,980,775 executions, 50 new corpus units, 15 coverage counters, peak RSS 475 MiB.
- Frozen corpus replay: PASS, 18/18 inputs.
- Post-run smoke: PASS, 100 runs.
- Findings: no crash, timeout, or sanitizer finding recorded.

## Target and scope

The profile calls the unchanged `ospf_hdr_sanity_check` function from the official OpenBSD 8.0 `usr.sbin/ospfd/packet.c` source archive. It tests the OSPFv2 header admission and length checks with a configured interface. It does not start `ospfd` or cover raw-IP receive, neighbor state transitions, or full routing behavior. The host does not grant `CAP_NET_RAW`.

## Reproduction

Run `./build.sh`, then `./run-campaign.sh 1800 formal-LABEL`, followed by `./run-replay.sh formal-LABEL`. Source archive verification and source path are recorded in `source-lock.json`; logs are under `results/formal-20261128/`.

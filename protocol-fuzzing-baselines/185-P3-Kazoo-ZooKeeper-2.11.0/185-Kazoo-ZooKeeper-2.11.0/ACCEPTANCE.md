# Acceptance: Kazoo 2.11.0

## Result

- Formal campaign: PASS, 1,801 seconds, 58,934,207 executions, `cov=33` / `ft=87`.
- Frozen corpus replay: PASS, 46 disk seeds plus one embedded seed (47 executions).
- Post-run smoke: PASS, 100 runs.
- Findings: none reported by the formal campaign.

## Scope

This is an in-process client response/protocol parsing profile. It does not cover a live ZooKeeper server, quorum, TLS, session lifecycle, or network transport.

Logs and corpus are in `results/185-kazoo/`.

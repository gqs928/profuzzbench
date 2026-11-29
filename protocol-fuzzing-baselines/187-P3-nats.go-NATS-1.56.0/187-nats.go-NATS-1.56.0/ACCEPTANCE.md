# Acceptance: nats.go 1.56.0

## Result

- Formal campaign: PASS, 1,800.088 seconds, 41,502,134 executions, 172 newly interesting inputs, 499 total corpus entries.
- Frozen corpus replay: PASS, all 499 entries.
- Post-run smoke: PASS, 600 fuzz executions after collecting the same 499-entry baseline corpus.
- Findings: none reported by the formal campaign.

The 499 entries comprise 491 exported Go fuzz-cache inputs, three source testdata inputs, and five deterministic seeds embedded in the fuzz target. Logs and frozen corpus are in `results/187-natsgo/`.

## Scope

This is an in-process NATS control-stream parser profile. It does not claim a live server, connection/session state, TLS, or network transport coverage.

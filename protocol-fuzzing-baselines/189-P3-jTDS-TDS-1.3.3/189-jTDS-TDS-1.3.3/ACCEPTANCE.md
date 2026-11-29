# Acceptance: jTDS 1.3.3

## Result

- Formal campaign: PASS, 1,801 seconds, 781,929,714 executions, `cov=49` / `ft=147`; 14 generated corpus files; exit code 0.
- Frozen replay: PASS, 14 generated corpus files plus 29 initial seeds (43 physical inputs); Jazzer recorded 44 executions; exit code 0.
- Post-run smoke: PASS, 100 runs; exit code 0.
- Findings: no crash or exception in the formal run, replay, or smoke. An empty-input reproducer from an earlier preflight was run directly and exited 0; it is retained as a historical, unreproduced sample under `results/189-jtds/`.

## Scope

The harness drives jTDS response stream and token parsing over a synthetic in-memory packet. It does not cover a live SQL Server, login/session state, TLS, or network transport.

Raw logs, initial seeds, final corpus, and the historical reproducer evidence are in `results/189-jtds/`.

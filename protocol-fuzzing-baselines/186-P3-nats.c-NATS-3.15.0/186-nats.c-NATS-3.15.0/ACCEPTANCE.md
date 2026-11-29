# Acceptance: nats.c 3.15.0

## Result

- Formal campaign: completed normally in 1,842 seconds with exit code 0; 20,495,502 executions, `cov=769` / `ft=4400`.
- Frozen formal corpus: 1,632 files; replay loaded 1,321 unique inputs and exited 0.
- The replay invocation wrote two additional queue entries. They are kept separately in `results/final-verification/replay-new-corpus/`; the pre-replay snapshot remains `results/final-corpus/`. The replay working directory is retained as `results/replay-working-corpus/` for auditability.
- Post-run smoke: PASS, 100 fixed-seed runs, exit code 0.
- Findings: six LeakSanitizer events during the formal campaign; no timeout or OOM events. These are retained under `results/186-natsc/` and must be treated as findings, not a clean run.

## Scope

The harness calls the upstream parser in process. It caps declared payload sizes, including case-insensitive `HMSG` commands and numeric fields split across malformed lines, to prevent the harness from allocating attacker-declared multi-gigabyte payloads. This is not a live-server, connection/session, TLS, or network transport benchmark.

Raw campaign, replay, smoke logs, finding samples, and frozen corpus are in `results/186-natsc/`.

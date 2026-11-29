# Tedious TDS Parser Fuzz Baseline

Target: Tedious 20.4.3, the latest stable npm release checked on 2026-11-29. The official package requires Node.js >=22. The campaign runtime is Node.js 24.22.3 and Jazzer.js 4.0.0.

The target calls Tedious' production `lib/token/stream-parser` in process. It covers TDS response token parsing, including incremental input chunks. It does not open a database connection, test packet framing or session state, or cover a SQL Server.

Run `npm ci`, `python3 make_seeds.py`, then `npm run fuzz`. The formal campaign is 1,800 seconds. `npm run replay-findings` starts a fresh Node process for each retained parser finding.

Unexpected exceptions whose stacks identify Tedious parser source are retained as findings: the harness stores the first input for each exception type and source location and counts further occurrences. It filters only explicit parser rejections for malformed or unsupported protocol values. The unsupported-ENVCHANGE diagnostic is suppressed and counted to keep fuzz output bounded.

The seed directory contains the curated starting inputs plus coverage-increasing inputs from preflight and the formal campaign. The npm source archive and its integrity are recorded in `SOURCE-MANIFEST.md`; complete logs, findings, replay output, and final acceptance are in `results/`.

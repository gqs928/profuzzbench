# Acceptance: Tedious TDS Client Parser

Date: 2026-11-29

## Locked target

- Implementation: Tedious 20.4.3, current latest stable package checked at npm on 2026-11-29.
- Runtime: Node.js 24.22.3; Jazzer.js 4.0.0; `@jazzer.js/core` lock and dependency tree are in `package-lock.json`.
- Source: `source/tedious-20.4.3.tgz`; SHA-512 `8af1fedc28da814d9f9ddad47aa2ac587e67f123a1ca7ef84586132fc463720cffe126efaa38ffcdc8399a94c098e6275f1af4fb9f6741286fd0732631a49064`.

## Profile

The harness invokes Tedious' production `lib/token/stream-parser` in process and divides each input into small chunks to exercise incremental parsing. It covers TDS response tokens; it does not cover packet framing, a SQL Server connection, login/session state, or network behavior. Jazzer `cov` and `ft` are engine feedback counters, not source line coverage. This JavaScript profile does not claim ASan/UBSan coverage.

## Results

| Check | Result |
|---|---|
| 60-second preflight | 61 seconds; 1,794,770 executions; final `cov=545` / `ft=2784`; peak RSS 423 MiB. |
| Formal campaign | 1,801 seconds; 30,462,483 executions; 16,914 executions/s; `cov=546` / `ft=3577`; 5,661 new corpus units; peak RSS 407 MiB; exit code 0. |
| Final corpus | 3,126 physical input files, 619,971 bytes; replay completed 3,127 runs, 0 infrastructure errors, 0 new units. |
| Finding replay | All 21 retained sample files replayed in independent Node processes; all reproduced. These represent 16 distinct source locations. |
| Post-run smoke | Jazzer 100-run smoke completed with exit code 0. |

The 16 distinct unexpected parser exception sites are:

- `sspi-token-parser.ts`: lines 27, 28, 29, 30, 31, 34, 35, and 36; `RangeError` bounds failures.
- `fedauth-info-parser.ts`: lines 14, 18, 21, and 24; `RangeError` bounds failures.
- `env-change-token-parser.ts`: lines 165, 170, and 171; `RangeError` bounds failures.
- `value-parser.ts`: line 455; `TypeError` reading `name` from an undefined TVP type.

The finding samples are under `results/findings/`; independent replay evidence is `results/formal/finding-replay.log`. Finding counts are exception-site samples, not a claim that there are 16 distinct upstream root causes. Explicit malformed/unsupported-value parser errors are classified as protocol rejection. Tedious' repeated `Unsupported ENVCHANGE type` diagnostic was suppressed and counted: 21,421,934 events during the formal run. A circular-dependency warning from Node was also present at process exit.

No Docker image or container was built for this profile.

# Acceptance: radcli 2.0.2 RADIUS client

## Locked target and profile

- Official radcli 2.0.2 release archive; SHA-256 is in `source-lock.json`.
- The harness calls radcli's public `radcli2` Access-Request API. A loopback UDP mock RADIUS agent receives each real request and sends an Access-Accept with a correctly calculated Response Authenticator and a mutated EAP-Message attribute. This exercises request construction, UDP transport, authenticator validation, and response attribute decoding.
- Clang libFuzzer and ASan instrument radcli source. The profile uses Nettle 3.10.2. TLS/RadSec, accounting, DAE, and external server behavior are outside the profile.

## Required gates

- 60-second preflight reaches radcli instrumentation and completes with no sanitizer finding.
- Formal run reaches 1,800 seconds; retain run log, generated corpus and artifacts.
- Replay every frozen final corpus entry in a fresh fuzzer process while the mock agent runs; run a 100-input post-campaign smoke.
- Package source and dependency locks, source/build inputs, fuzzer binary, mock agent, logs, frozen corpus, replay tally and SHA-256.

## Results

- Formal run completed in 1,801 seconds with 2,030,647 executions, 3 new corpus units, `cov=604` / `ft=605`, and 430 MiB peak RSS; no sanitizer finding was reported.
- Fresh-process replay passed 7/7 final corpus inputs.
- The 100-run post-campaign smoke completed without a sanitizer finding.
- `cov`/`ft` are sanitizer feedback features, not line coverage.

# Acceptance: OpenBGPD 9.3 BGP peer

## Locked target and profile

- Official OpenBGPD 9.3 source archive; detached signature verified with Claudio Jeker's OpenBSD signing key. SHA-256 and key fingerprint are recorded in `source-lock.json`.
- The profile runs the real OpenBGPD daemon in an isolated user, mount, and network namespace and drives BGP-4 over TCP/1179 with AFLNet's BGP response-state feedback. `-n` disables compile-time instrumentation, so this is not a source-coverage measurement.
- The configured peer is passive and loopback-only. This profile covers the BGP OPEN/KEEPALIVE peer state machine; it does not claim route policy, external peers, or production routing coverage.

## Required gates and results

- Unified entry point: `./run.sh OUTDIR DURATION_SECONDS SEED`. The output directory must be empty. The wrapper records the requested duration and AFLNet seed, then delegates to `run-campaign.sh`; the existing isolated user/network namespace and BGP service lifecycle remain in use.
- This target uses AFLNet's black-box BGP response-state feedback. It does not report source coverage. The namespace setup requires Linux user namespaces and `unshare`; this package does not provide a Docker replacement.

- The accepted clean formal AFLNet campaign ran for 1,800.266 seconds and exited 0. It completed 2,410 executions, retained 6 paths at 100% reported stability, 0 crash/hang, and 11 MiB peak RSS. AFL bitmap coverage is 0.00%; this profile reports only black-box response-state feedback, not source coverage. Evidence is under `results/formal-20261128-clean/`.
- The formal initial corpus contains only the six `.bin` BGP protocol samples. The final frozen `replayable-queue` contains 6 entries; all 6 replayed successfully against a fresh isolated daemon, with per-input status and tally under `results/replay-formal-clean-20261128/`.
- The post-campaign smoke completed exactly 100 OPEN/KEEPALIVE handshakes. The isolated daemon is restarted for every handshake; all 100 received a 49-byte OPEN and a 19-byte KEEPALIVE.
- The independent package contains the signed source, seed and tool locks, patches, daemon binary, scripts, campaign/replay/smoke evidence, and this acceptance record.

Earlier attempts remain in `results/` for traceability but are not used for the accepted statistics: the first two formal runs included non-protocol seed files, and the clean-seed v3 attempt was terminated after the fuzzer did not stop cleanly. The accepted clean run uses the wrapper's direct SIGINT to AFLNet and exits normally.

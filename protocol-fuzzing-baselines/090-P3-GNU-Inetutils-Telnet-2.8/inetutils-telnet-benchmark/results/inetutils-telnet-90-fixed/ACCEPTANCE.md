# GNU Inetutils Telnet 2.8 baseline acceptance

## Target and scope

- Latest stable target: GNU Inetutils 2.8, announced 2026-04-29. Upstream release note: <https://lists.gnu.org/archive/html/info-gnu/2026-04/msg00012.html>.
- Target: the real `telnetd` through `inetd`, bound only to container loopback `127.0.0.1:2323`; Docker used `--network none`. The login handler is the package's local echo stub. System authentication and a production shell are outside this profile.
- Fuzzer: AFLNet commit `0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732`; eight fixed Telnet seeds; the adapter extracts Telnet negotiation/subnegotiation response states. The local parser patch handles a trailing lone IAC byte and has a regression test.
- The full GNU release archive is included because the smaller Git source archive omits generated build files. Hashes and signature verification limits are recorded in `source/`. The GPG signature is mathematically valid, but its signing key is expired; this package does not assert current key trust.

## Build and smoke evidence

- Exact source, patch, target binary hashes, compiler and pinned base-image digest: `results/inetutils-telnet-90-fixed/build-lock.txt`.
- Telnet response parser regression test: `results/inetutils-telnet-90-fixed/build-evidence-parser-test.log`.
- The pre-run and post-run network smoke tests both passed at `127.0.0.1:2323`, received 75 response bytes including Telnet IAC negotiation and the login prompt: `preflight/telnet-smoke.json`, `post-smoke/telnet-smoke.json`.
- The eight seed hashes passed both pre-run and post-run verification.

## Accepted formal run

The accepted run started at `2026-11-16T14:26:52Z` and ended at `2026-11-16T14:56:56Z`; `campaign-duration-seconds.txt` records 1,801 seconds. AFLNet exited 0. The runner's wrapper exit code is 124 by design: its 1,800-second timer sent the graceful stop signal after the configured duration.

Final AFLNet counters from `aflnet-out/fuzzer_stats`: 7,848 executions, 357 total paths, 349 paths found, 49 variable paths, 95.05% stability, 1.79% AFLNet bitmap coverage, 0 unique crashes and 0 unique hangs; `cycles_done=0`. Bitmap coverage is an AFLNet feedback counter, not source-code coverage.

The final queue replay used the packaged helper (`replay.py` SHA-256 `3e17f2bef4fd6f8c69ab23ee993c69ed2317bc115be44592a68cb94271388a0d`) and `queue-replay-final.json` covered all 357 queue entries: 357 connections, 357 full payload sends, 357 cases with the server process alive, 0 send errors, and 0 connection failures. The replay helper records transport stages separately. A first replay attempt that did not satisfy its own check is retained under `diagnostics/replay-first-attempt/` and is explicitly excluded.

A prior diagnostic fuzz attempt stalled in the Telnet response parser. It is excluded from the accepted metrics; the triggering one-byte IAC response is covered by the added regression case, and the fixed parser passed the unit test before the accepted run. Diagnostic evidence is under `results/inetutils-telnet-90/diagnostics/`.

## Docker cleanup

The exact completed container and dedicated image are recorded in `docker-cleanup.txt`. After accepting the run, that container and its dedicated image were removed before the final ZIP was generated. Shared base images were retained.

This protocol package contains no per-protocol experience entry. Reusable automation-framework lessons belong only in the central `基准化经验库.md`.

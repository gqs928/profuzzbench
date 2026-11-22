# Acceptance criteria

- The source tag is the upstream release marked latest at the recorded verification date; the build log, base image digest, dependency hashes, compiler packages, and image ID are saved.
- The 93 same-release upstream corpus items are included, copied without byte changes, hash-locked, and replayed through the official outstation fuzz entry point before the campaign.
- The harness is the upstream `LLVMFuzzerTestOneInput` implementation. The reported scope states that this is an in-process outstation/link-frame profile, not a TCP-server or full-session benchmark.
- The 60-second preflight must finish without target crashes or sanitizer reports; formal execution is gated on that preflight.
- Formal duration is measured with a monotonic clock and the requested duration is 1,800 seconds. The raw libFuzzer log, exit status, final-corpus replay, and all artifacts are retained.
- The fuzzer exit code and final queue replay must both pass for a completed delivery. Any sanitizer/crash artifact must be triaged and reported rather than silently removed.
- The protocol ZIP contains the profile, official seed corpus, source provenance, and run evidence. The centralized experience library remains separate.

## Completed result — 2026-11-20

- Source: upstream OpenDNP3 3.1.2; 93 same-release official seeds copied byte-for-byte.
- Preflight: 60-second fuzz run completed with exit 0 after 490,195 executions; all 93 initial seeds and all 1,107 preflight queue files replayed successfully.
- Formal: requested 1,800 seconds; measured monotonic wrapper duration 1,805.107973 seconds; libFuzzer reported 11,913,764 runs in 1,801 seconds and exited 0. Final feedback was `cov=7786`, `ft=28998`, 3,266 corpus items, average 6,615 exec/s and 473 MiB peak RSS.
- Replay: all 93 initial seeds and all 3,392 final queue files replayed with status `ok`.
- Triage: zero crash artifacts and no ASan/UBSan reports.
- Docker image and dangling image cleanup are recorded in `CLEANUP.txt`; no active test container or Docker build cache remains.

Scope remains the upstream in-process DNP3 link-frame/outstation fuzz entry point. It does not cover a TCP listener or a complete client/server session.

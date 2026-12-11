# Acceptance record — websockets 17.4

## Target and reproducibility

- Target: `websockets.frames.Frame.parse(mask=True)` in the Python `websockets` 17.4 source distribution.
- Fuzzer: Atheris 3.1.0 with its libFuzzer engine and Python bytecode instrumentation; CPython 3.14.4 on Ubuntu 26.04 amd64.
- Upstream source SHA-256: `09d3939b70df0c8ad2da145ebd50978bccaee1d565e838b0e7921a34d38571eb`.
- Atheris wheel SHA-256: `315a0b5c819852b1ffe1ca72efc389c7724881f2c33e4aacb8c6bcec49bd5011`.
- Ubuntu APT package versions are recorded in the build lock and container package inventory; the Ubuntu repository snapshot itself is not pinned.
- The 14-seed manifest is exact and hash-verified. Valid frames come from the pinned implementation's `Frame.serialize(mask=True)` with a fixed mask key; the remaining inputs cover reserved fields/opcodes, masking, control frames, fragmentation, extended lengths, and truncation.
- Scope is one in-process frame parser. Network listeners, HTTP handshake, TLS, extension negotiation, and cross-frame message assembly are excluded. Atheris `cov`/`ft` values are instrumentation features, not source line coverage.

## Runs and checks

- Build smoke: 1,000 runs, exit 0.
- Preflight: 61 seconds, 1,766,415 executions, 345 new units, 28,957 exec/s, 57 MiB peak RSS, exit 0.
- Formal campaign: libFuzzer reports `Done 37284255 runs in 1801 second(s)`; 37,284,255 executions, 747 new units, `cov=79`, `ft=415`, average 20,701 exec/s, 56 MiB peak RSS, exit 0, no crash artifact. Atheris' Python instrumentation and wheel are not ASan/UBSan-instrumented, so this result does not claim sanitizer coverage.
- Post-run merge/replay: all 111 formal corpus inputs were processed; 55 retained inputs represent 415 features and 79 coverage edges. The merge log has a successful completion record and no subprocess failure.
- Post-smoke: 1,000 runs, exit 0. SHA-256 inventories prove the formal corpus did not change during merge or post-smoke, and the 14 canonical seeds still match the manifest.
- An initial merge attempt exposed two runner defects (non-executable harness, then a missing pinned-venv `PATH` in libFuzzer subprocesses). Both rejected attempts and their misleading status-zero output are preserved under `results/formal-30m/diagnostics/merge-invocation-failures/`; only the corrected 55-input merge is accepted.
- A host-Python seed verification attempt imported the host's unrelated `websockets` package and is preserved under `results/diagnostics/host-python-seed-check/`. It did not modify seeds or start fuzzing. All accepted seed checks run in the pinned virtual environment.

Detailed engine output, manifests, build lock, corpus inventories, merge and smoke logs, image/container inspection and cleanup evidence are under `results/`. The Docker image and formal container were removed after package validation; see `results/formal-30m/container-cleanup/CLEANUP.md`.

## 2026-12-06 — Loopback TCP direct-drive path

The network path runs the actual `websockets.asyncio.server` on loopback TCP. Atheris inputs are sent as RFC 6455 frame bytes after HTTP Upgrade, with the original 1 MiB `max_size`; the client attempts a masked WebSocket close handshake. The six-second short run completed with 276 executions, 274 Upgrade callbacks, 88 messages, 63 MiB RSS, exit 0, and no `socket.send()` warning.

The new network formal run completed 1,801 seconds with exit 0: 186,320 executions, 643 new units, 67 MiB peak RSS, 185,635 Upgrade callbacks, 112,608 messages, and 185,634 close callbacks. Preserve the 141,954 `socket.send() raised exception.` asyncio transport warnings. Atheris also reported that its sanitizer hooks were unavailable, so this run does not establish ASan/UBSan coverage. No crash artifact was produced; the fuzzer process exited normally and no server/fuzzer process remained. The in-process `Frame.parse()` formal result remains a separate profile and is not substituted for this TCP result.

Evidence is in `network-build/results/direct-network-formal-close-handshake-30m-2026-12-06/`; the report is `../deliverables/12-protocol-baselines-2026-11-03-framework/089-python-websockets-DIRECT-DRIVE-ACCEPTANCE-2026-12-06.md`.

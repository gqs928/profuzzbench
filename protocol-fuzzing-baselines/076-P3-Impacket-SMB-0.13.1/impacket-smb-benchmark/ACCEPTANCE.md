# Acceptance record

Status: the historical in-process parser campaign remains accepted. The 2026-12-09 direct TCP campaign completed with preserved target exceptions; it is not a clean, finding-free pass.

- Implementation: Fortra Impacket 0.13.1, pinned to the official release and PyPI source archive SHA-256.
- Historical target: in-process SMB2/SMB3 wire-structure parsing in upstream `impacket.smb3structs`.
- Direct target: Impacket 0.13.1 `SimpleSMBServer` over loopback TCP, with RFC 1002 session framing and calls into upstream `SMBSERVER.processRequest`.
- Direct scope: SMB2/3 request parsing and response generation for negotiate, session, tree, read/write, create, compound, and transform inputs. Each mutation gets a fresh connection. SMB1, authenticated share access, a remote server, and a complete SMB client workflow are outside scope.
- Engine: Atheris 3.1.0 / LLVM libFuzzer with Python bytecode instrumentation; one worker.
- Seeds: deterministic SMB2/3 request/response corpus generated from Impacket's upstream structure classes.
- Preflight: passed 2026-11-13 UTC; 61 engine seconds, 41,453 executions, 186 new units, 184 Python coverage edges, 883 features, 50 MB peak RSS, exit code 0, no failure markers.
- Formal: 1,801 engine seconds (outer interval `2026-11-13T21:11:00Z`–`2026-11-13T21:41:01Z`), 555,056 executions, 304 new units, 184 Python coverage edges, 1,071 features, 50 MB peak RSS, 153 saved corpus files, exit code 0, and an empty `failure_markers` list. Raw output and machine-readable metrics are in `results/impacket-smb-30m-20261113/`.
- Direct short check: requested 5 seconds, 6 seconds observed; 6,988 executions, 479 coverage counters, 856 features, and 6,980 SMB PDUs processed. A valid negotiate probe produced a 160-byte response that the TCP client received.
- Direct formal: 1,801 engine seconds / 1,806 seconds outer wall span; 1,045,895 executions, `cov=601`, `ft=1,898`, 804 new units, 206 final corpus files, and 84 MiB peak RSS. Exit 0.
- Direct counters: 1,044,992 PDUs sent and processed, 30,788,296 response bytes generated, and 31,512,956 response bytes received. Fuzzer execution and PDU counts differ because empty and out-of-profile SMB1 inputs are skipped.
- Findings: 252 unique Impacket exception signatures and 20,870 total exceptions. One input and JSON sidecar per signature were retained. No uncaught traceback, libFuzzer crash artifact, or timeout artifact was observed. This Atheris profile does not use ASan/UBSan instrumentation.
- Fresh-process replay reproduced `Exception: OID tag not found 54` from sample SHA-256 `2d829d1e1f23c3a048448cb04e23715b2926bd6c75d2f90e62f7bf9edddf7809`; one PDU reached `processRequest`. Evidence is in `results/direct-smb-finding-replay-20261209/`.
- Direct raw log, corpus, counters, findings, timing, parameters, and machine-readable summary are under `results/direct-smb-formal-30m-20261209/`. The earlier interrupted attempt remains under `results/direct-smb-formal-first-finding-20261209/`.
- The historical raw log contains three libFuzzer startup warnings about optional `__sanitizer_*` callback symbols being unavailable. The direct campaign also recorded three such compatibility warnings; these are not sanitizer diagnostics. Its target exceptions are reported as findings and must not be described as a clean pass.
- Candidate package `76-Impacket-SMB-0.13.1-candidate.zip` passed ZIP CRC validation and SHA-256 `2d299652f6b67b74bbc55cf4bf64a3f472bb8fcf73e90c73901108b076964364` before cleanup. With no containers referencing it, the 319,371,732-byte image ID `sha256:cfda4d637fc2e63cc28e343bcf564b3814400159e6b29af436bb7a74b6c86a7a` was removed with `docker image rm --no-prune`; both ID and tag were confirmed absent. Evidence: `build-logs/cleanup.json`.
- Final standalone ZIP CRC passed after adding the cleanup evidence; its sidecar SHA-256 is stored alongside the central delivery package.

Report Atheris/libFuzzer execution, elapsed time, Python coverage edges/features, corpus growth, exit code, and failure markers. AFLNet stability/bitmap, server readiness/listener, and network replay metrics do not apply. The 30-minute campaign passed without uncaught Python exceptions or libFuzzer failure markers, and saved logs/metrics/corpus. Candidate ZIP CRC/SHA-256 validation and exact image cleanup after confirming no container references are recorded in `build-logs/cleanup.json`. Framework guidance belongs only in the central aggregated experience library.

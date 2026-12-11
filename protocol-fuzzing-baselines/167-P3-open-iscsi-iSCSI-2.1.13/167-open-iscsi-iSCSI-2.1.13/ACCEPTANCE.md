# Acceptance: open-iscsi iSCSI 2.1.13

Source tag and commit are locked in `source-lock.json`: `2.1.13`, commit `40f6b2944f8a8553ad57975d1f2bb512cc23d7d1`.

The original Clang 21 libFuzzer + ASan/UBSan formal round used an AF_UNIX socketpair and ran 1,801 seconds, completing 86,278,042 executions. Final feedback was `cov=104`, `ft=155`, 29 corpus entries, and 353 MiB peak RSS. Its frozen corpus replay and 1,000-run smoke passed. This evidence applies to that socketpair parser harness only; the separate direct-TCP result follows.

The target calls upstream `iscsi_io_recv_pdu()` over a per-input loopback TCP mock-target connection. It measures TCP byte framing, length and padding checks, and PDU opcode dispatch. It does not call `iscsi_login_rsp()` or cover higher-level login negotiation, authentication, kernel transport, or session lifecycle. The original smoke's 48-byte Login Response seed demonstrated the receive path; it was not a full target session. Reproduce with `fuzz/build.sh`, `fuzz/run-formal.sh`, `fuzz/run-replay.sh`, and `fuzz/run-smoke.sh`.


## Direct loopback TCP formal acceptance (2026-12-08)

The prior socketpair formal result is retained for its original scope. The new direct TCP harness sends each fuzz input from a local mock iSCSI target over loopback TCP into upstream `iscsi_io_recv_pdu()`. The 1,801-second campaign completed with exit 0, 10,154,077 executions, `cov=107`, `ft=158`, 259 newly added units, and 354 MiB peak RSS. Counters recorded 8,906,502 successful TCP sessions, 941,527,456 peer bytes, and 6,235,884 parsed PDUs. The 29-file final corpus (2,754 bytes) replayed in 30 executions including engine initialization; 28 inputs created TCP sessions and 22 returned parsed PDUs. Loopback TCP TIME_WAIT entries reached the host kernel cap of 32,768 during the high-rate run. One 84-byte `slow-unit` was measured at 11 seconds in the formal run, but deterministic replay completed in 0 ms. Preserve it as a nonreproducible slow-unit observation; no crash artifact or ASan/UBSan diagnostic occurred. The harness scope remains PDU receive framing, payload/padding checks, and opcode dispatch; full Login/session/authentication is not covered.

# Acceptance: open-iscsi iSCSI 2.1.13

Source tag and commit are locked in `source-lock.json`: `2.1.13`, commit `40f6b2944f8a8553ad57975d1f2bb512cc23d7d1`.

The Clang 21 libFuzzer + ASan/UBSan formal round ran 1,801 seconds and completed 86,278,042 executions. Final feedback was `cov=104`, `ft=155`, 29 corpus entries, and 353 MiB peak RSS. All 29 frozen corpus files replayed successfully (30 replay executions including engine initialization). The post-run smoke completed 1,000 executions. No crash or sanitizer diagnostic was observed.

The target calls upstream `iscsi_io_recv_pdu()` over a per-input socketpair. It measures TCP byte framing, length and padding checks, and PDU opcode dispatch. It does not call `iscsi_login_rsp()` or cover higher-level login negotiation, authentication, kernel transport, or session lifecycle. The smoke's 48-byte Login Response seed demonstrates the receive path; it is not a full target session. Reproduce with `fuzz/build.sh`, `fuzz/run-formal.sh`, `fuzz/run-replay.sh`, and `fuzz/run-smoke.sh`.

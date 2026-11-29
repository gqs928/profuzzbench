# open-iscsi iSCSI 2.1.13 profile

The Clang 21 libFuzzer target feeds fuzzed TCP bytes through upstream `iscsi_io_recv_pdu()` using a per-input socketpair. The 1,801-second ASan/UBSan campaign completed 86,278,042 executions (`cov=104`, `ft=155`); all 29 final corpus inputs replayed, and the 1,000-run post-run smoke passed.

The measured scope is TCP PDU receive framing, payload length/padding checks, and opcode dispatch. It does not cover the higher-level login state machine, authentication, kernel transport, or a live target. Full commands and limitations are recorded in `ACCEPTANCE.md`.

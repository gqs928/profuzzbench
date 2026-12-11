# open-iscsi iSCSI 2.1.13 profile

The original Clang 21 libFuzzer + ASan/UBSan campaign used a per-input AF_UNIX socketpair and completed 1,801 seconds with 86,278,042 executions (`cov=104`, `ft=155`); that result is retained for its original parser-only harness scope. A separate direct-TCP campaign is recorded below and uses a loopback mock iSCSI target.

Both campaigns measure PDU receive framing, payload length/padding checks, and opcode dispatch. The direct-TCP profile sends bytes over loopback into the upstream receive function; neither campaign covers a completed higher-level login state machine, authentication, kernel transport, or a remote target. Full commands and limitations are recorded in `ACCEPTANCE.md`.


## Direct TCP entry result (2026-12-08)

PASS with retained slow-unit observation: 1,801 s direct-TCP formal run, exit 0; 10,154,077 libFuzzer executions, cov=107/ft=158, 259 new units, peak RSS 354 MiB; 8,906,502 per-input loopback TCP sessions, 941,527,456 peer bytes, 6,235,884 successfully parsed PDUs. Final corpus: 29 files/2,754 bytes; replay: 30 executions including init, 28 TCP sessions, 22 parsed PDUs, exit 0. Loopback TCP TIME_WAIT reached the host cap of 32,768 entries. One 84-byte slow-unit took 11 s during formal and replayed in 0 ms; preserve it as nonreproducible latency evidence, not a reproducible timeout. No crash or ASan/UBSan diagnostic. Scope is PDU receive framing/payload/padding/opcode dispatch, not full Login/session/authentication. Evidence: results/direct-tcp-formal-1800s-20261208/, results/direct-tcp-corpus-replay-20261208/, results/slow-unit-replay-20261208/.

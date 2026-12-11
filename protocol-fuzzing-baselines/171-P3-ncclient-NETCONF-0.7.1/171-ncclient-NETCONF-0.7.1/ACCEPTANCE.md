# Acceptance: ncclient NETCONF over SSH

## Scope and method

The new direct path starts the production `ncclient` client, connects over loopback TCP to a local Paramiko SSH peer, opens the `netconf` subsystem, exchanges NETCONF base:1.0 hello messages, sends a real RPC, and passes the fuzzed reply body through ncclient's response and XML parsing code. It demonstrates an SSH/NETCONF session and protocol traffic to the target library. It does not model a real device, device-specific capabilities, or authentication other than SSH `none`.

## New direct-path evidence (2026-12-08)

- **Short check:** `results/ssh-netconf-short-20261208-final/`; 23 inputs, each established SSH, completed hello and RPC; exit 0. 8 replies parsed, 9 raised expected `XMLSyntaxError`, and 6 raised expected `UnicodeDecodeError`; peer errors 0. No traceback or fuzzer artifact. Earlier development attempt r4 exited 77 due to a harness cleanup bug; it was fixed, and the final short check is clean.
- **Formal campaign:** `results/ssh-netconf-formal-1800s-20261208/`; 1,801 seconds, 10,334 executions, `cov=212`, `ft=235`, 42 new inputs, peak RSS 78 MiB, exit 0. All 10,334 inputs established SSH, completed NETCONF hello and sent an RPC; 1,381 replies parsed, 3,843 rejected with `XMLSyntaxError`, and 5,110 with `UnicodeDecodeError`; peer errors 0. No libFuzzer artifact was produced.
- **Observed peer teardown diagnostics:** the formal run logged 116 Paramiko subsystem teardown tracebacks when mock-peer `channel.close()` encountered `EOFError`, plus connection-reset messages. These are harness peer-cleanup diagnostics, not target crashes; do not describe this formal run as having no diagnostics. Cleanup was made tolerant afterward.
- **Final corpus replay:** `results/ssh-netconf-corpus-replay-20261208/`; 14 corpus inputs plus initialization (15 executions), all completed SSH/hello/RPC; 13 replies parsed, one `XMLSyntaxError`, one `UnicodeDecodeError`; exit 0, peer errors 0.

## Verdict

The direct SSH/NETCONF path short check and 1,801-second formal campaign completed. The campaign has expected malformed-reply exceptions and recorded mock-peer teardown diagnostics; no target crash artifact was produced. The earlier parser-only campaign remains separate evidence and is not used to claim SSH coverage.

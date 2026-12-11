# Unified direct-drive entry — 171

Run `./run.sh OUTDIR DURATION_SECONDS SEED`. Each fuzz input starts a local NETCONF peer over loopback SSH and the `netconf` subsystem. The peer completes SSH key exchange and base:1.0 hello exchange, reads a real ncclient RPC, then returns the fuzzed response body over the encrypted SSH channel. Logs record peer sessions, completed hello exchanges, RPC requests, reply bytes, parsed replies, expected protocol errors, exit status, and artifacts.

Target scope: ncclient SSH transport, NETCONF subsystem/session, NETCONF 1.0 framing, RPC response parsing, and XML handling. It does not cover a real device, device-specific capabilities, or authentication mechanisms beyond SSH `none`.

Acceptance evidence and the recorded Paramiko teardown diagnostics are in `ACCEPTANCE.md`.

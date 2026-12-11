# Status: direct SSH/NETCONF path complete

The production ncclient client now runs through a loopback SSH peer, NETCONF subsystem, hello exchange, RPC, and reply parsing. The final short check, 1,801-second direct-path campaign, and corpus replay are documented in `ACCEPTANCE.md`. The formal campaign exited 0 with no libFuzzer crash artifact, while recording expected malformed-reply errors and 116 Paramiko peer teardown tracebacks; those diagnostics remain explicit in the acceptance record. Earlier parser-only campaign metrics are separate and do not establish SSH path coverage.

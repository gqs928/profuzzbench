# IEC-104 direct-network entry diagnostics

These attempts are retained separately from accepted run evidence.

- `direct-network-smoke-2026-12-06`: first Jazzer launch was rejected by Jazzer's SSRF detector on the harness's hard-coded localhost socket before the target accepted any connection. The generated crash artifact is a harness permission configuration issue, not evidence of an upstream j60870 defect. The final harness permits only the ephemeral loopback host and port.
- `direct-network-smoke-r2-2026-12-06`: 739 executions and 738 TCP connections, but no ASDU callbacks. This exposed a missing IEC-104 StartDT activation handshake. The run wrapper returned 71 and the run is not accepted.
- `direct-network-smoke-r3-2026-12-06`: added StartDT act/con validation; 97 total executions, 96 server connections and 74 decoded ASDU callbacks, exit 0. The 739 executions include the 96-file seed replay. This validates protocol-path delivery and fuzz activity. The separate 1,801-second formal run found 175 asynchronous `aSduListener` NullPointerExceptions at upstream `Connection.java:411`; exit 0 does not mean no findings.

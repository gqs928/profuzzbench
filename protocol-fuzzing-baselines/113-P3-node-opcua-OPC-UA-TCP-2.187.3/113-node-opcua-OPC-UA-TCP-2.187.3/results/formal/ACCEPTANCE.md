# Acceptance criteria — node-opcua 2.187.3

- Build uses the official release source archive/commit and `node-opcua@2.187.3`; the runtime is locked and recorded.
- Parser unit test passes for UACP lengths, malformed tails and state extraction.
- Preflight protocol smoke completes HEL/ACK, OPN/OPNF, GetEndpoints and client session read/write (42 -> 43).
- All 38 source-derived seeds replay before formal fuzzing with no infrastructure failures; valid/stateful inputs are sent one UACP frame at a time with a response wait after each frame, matching AFLNet's `send_over_network` behavior. HEL, HEL+OPN, service requests, and CloseSecureChannel are checked for their expected ACK/OPN/MSG responses; parser fixtures may return protocol errors or EOF, but must leave the target alive. The replay gate blocks formal fuzzing on any failed live/stateful seed.
- Formal AFLNet mutation time is at least 1,800 seconds with normal exit and recorded timer anchor.
- Final queue is fully replayed with per-sample event and target-liveness classification; silent parser-negative cases are not mislabeled as crashes.
- Post-run smoke and listener shutdown pass; package, hashes and cleanup evidence are verified.

## Formal result — 2026-11-20

- Official latest stable: v2.187.3; npm runtime: `node-opcua@2.187.3`.
- AFLNet exit 0; requested mutation time 1,800s, measured 1,800.179s; overall wall time 2,053.567s.
- 1,144 executions, 38 response-state paths, 4 cycles, 100% stability, 0 crashes, 0 hangs; bitmap feedback is 0% and is not source coverage.
- Initial seeds and final queue: 38/38 replayed in each set, 35 response events and 3 expected EOF events per set; zero infrastructure failures, target exits or sanitizer findings.
- Target reset hook: 1,222 successful restarts; median 874ms, p95 913ms, maximum 1,036ms.
- Before/after protocol smoke passed; listener closed after the run.

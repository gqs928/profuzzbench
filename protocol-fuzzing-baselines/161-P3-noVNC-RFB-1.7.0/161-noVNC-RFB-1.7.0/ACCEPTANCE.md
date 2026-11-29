# Acceptance: noVNC RFB 1.7.0

## Target and scope

The pinned noVNC 1.7.0 source is commit `63107bd06d9e1f6136ff21aeda8cd62cbf0d433e`. Jazzer.js 4.0.0 with Node.js 24.22.3 calls the upstream `RFB.prototype._handleMessage` after framing input with `Websock._recvMessage`. The harness initializes the upstream framebuffer decoders and supplies a mocked display.

This is an in-process RFB server-message and decoder baseline. It does not cover the RFB handshake, WebSocket transport, a live VNC server, or state carried across messages. Jazzer `cov` and `ft` are engine feedback counters, not source-line coverage. Native ASan/UBSan do not apply to this JavaScript target.

## Formal run

The campaign started from the six fixed seeds in `seeds/` and ran for 1,801 seconds with a 5-second per-input timeout and a 4,096 MiB RSS limit.

| Metric | Result |
|---|---:|
| Executions | 1,270,718 |
| Mean throughput | 705 exec/s |
| Final engine feedback | `cov=637`, `ft=2504` |
| Newly added units | 2,091 |
| Peak RSS | 1,326 MiB |
| Exit status | 0 |
| Crash artifacts | 0 |

The final campaign corpus contains 519 files (70,167 bytes). Its replay loaded 519 inputs, reported 520 runs, and exited 0 with `cov=637` / `ft=2504`. The 100-run post-check exited 0 with `cov=176` / `ft=295`. The portable profile smoke script was also run successfully from `fuzz/` with its locked dependencies.

The formal log includes rejected XVP, Fence, and framebuffer messages emitted by the target. These are protocol-decoder diagnostics; they produced no crash artifact or sanitizer report. A 20-byte file named `crash-7ee27143114be605cf4827c1ac96b5a4f3184253` was present in the earlier local harness directory; it independently replayed without an exception and is not counted as a finding or a formal-run artifact.

The initial interrupted exploration and its growing corpus remain in the working profile for audit history. The accepted final corpus is isolated at `results/final-corpus-2026-11-27/`; the older `results/formal-corpus/` directory is not the accepted final corpus.

## Evidence

- `results/formal-run-2026-11-27.log`
- `results/final-corpus-replay-2026-11-27.log`
- `results/post-run-smoke.log`
- `results/final-corpus-2026-11-27/`
- `seeds/initial-SHA256SUMS`

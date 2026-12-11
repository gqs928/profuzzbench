# Acceptance: noVNC RFB 1.7.0

## Target and scope

The pinned noVNC 1.7.0 source is commit `63107bd06d9e1f6136ff21aeda8cd62cbf0d433e`. Jazzer.js 4.0.0 with Node.js 24.22.3 calls the upstream `RFB.prototype._handleMessage` after framing input with `Websock._recvMessage`. The harness initializes the upstream framebuffer decoders and supplies a mocked display.

The earlier in-process campaign is a separate RFB parser baseline; it does not certify a network path. A new direct-drive profile now establishes an actual RFB 3.8 session over loopback WebSocket before delivering server messages into the production receive callback and `RFB.prototype._handleMessage`. It covers one server message per session, with canvas drawing stubbed; it does not cover a live VNC server or a stateful multi-message framebuffer session. Jazzer `cov` and `ft` are engine feedback counters, not source-line coverage. Native ASan/UBSan do not apply to this JavaScript target.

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


## Direct RFB/WebSocket driver formal run (2026-12-08)

The package entry `./run.sh OUTDIR 1800 20261208` completed 1,803 seconds in fork mode. The loopback peer negotiated RFB 3.8 version, None security, SecurityResult, and ServerInit; fuzzed server messages then entered the upstream WebSocket receive path.

| Metric | Result |
|---|---:|
| Fuzzer executions | 55,354 |
| Final engine feedback | `cov=1237`, `ft=1022` |
| Worker inputs / loopback connections | 54,880 / 54,880 |
| Fuzz server messages | 54,830 |
| Production RFB handler calls | 274,349 |
| Async target exceptions | 0 |
| Timeout artifacts | 1 |
| Crash / OOM artifacts | 0 / 0 |
| Wrapper exit status | 2 (finding-bearing) |

The timeout artifact is `results/direct-rfb-formal-fork-20261208/artifacts/timeout-5337797776190edef9f55f0ae24463a454174102` (20 bytes). Preserve it as a finding; this is not a clean/no-finding pass. Earlier direct-driver exploration also retains the distinct `zlib inflate failed` exception and the `0000d00000` 5-second timeout. Two short checks passed with real WebSocket/RFB exchanges and nonzero production-handler counters. The older in-process formal result above remains independent evidence and was not repeated.

Evidence: `results/direct-rfb-formal-fork-20261208/run.log`, `run-parameters.txt`, `exit-code`, `stats/`, `findings/`, `artifacts/`, and the generated corpus.

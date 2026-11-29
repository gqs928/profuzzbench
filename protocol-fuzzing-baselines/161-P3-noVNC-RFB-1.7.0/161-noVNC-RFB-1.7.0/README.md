# noVNC RFB baseline profile

This profile fuzzes the upstream RFB server-message handler and framebuffer decoders through `Websock._recvMessage` and `RFB.prototype._handleMessage`. The display is mocked; RFB handshake, WebSocket transport, live-server behavior, and cross-message session state are outside the measured scope.

The source and exact commit are locked in `source-lock.json`. Six deterministic protocol seeds are in `seeds/`; their checksums are in `seeds/initial-SHA256SUMS`. The portable Jazzer.js harness and pnpm lockfile are in `fuzz/`. Local installed dependencies under `work/` and `fuzz/node_modules/` are excluded from the delivery archive.

Use `fuzz/run-formal.sh` for a 1,800-second run, `fuzz/run-replay.sh` to replay the final corpus, and `fuzz/run-smoke.sh` for the 100-run post-check. libFuzzer `cov` and `ft` are engine feedback counters, not source-line coverage.

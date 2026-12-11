# Unified run entry — 161

`./run.sh OUTDIR DURATION_SECONDS SEED` launches noVNC's real RFB client against the package's loopback WebSocket peer. The peer completes RFB 3.8 version, security, and ServerInit messages, then sends fuzzed server-message bytes over the established session. The entry records copied seeds, generated corpus, parameters, logs, exit status, and the connection/message/handler counters beneath `OUTDIR`.

Target scope: one server message per RFB session through production WebSocket receive handling and `RFB.prototype._handleMessage`; canvas drawing is stubbed. It does not cover a stateful multi-message framebuffer session or a live VNC server.

Entry 161 requires the pinned Node.js runtime. Put it on `PATH` or set `NODE_BIN=/absolute/path/to/node`; the entry installs Jazzer.js dependencies with the frozen pnpm lockfile only when they are absent. It disables only Jazzer's SSRF detector because loopback networking is intentional. Fork mode continues after timeouts/crashes while retaining Jazzer artifacts; exceptions from the asynchronous RFB handler are recorded as unique input and stack pairs under `OUTDIR/findings/`. The entry returns status 2 if it records a target exception, crash, or timeout. Docker is not needed for this client profile. The earlier in-process parser formal evidence remains separately documented in `ACCEPTANCE.md`.

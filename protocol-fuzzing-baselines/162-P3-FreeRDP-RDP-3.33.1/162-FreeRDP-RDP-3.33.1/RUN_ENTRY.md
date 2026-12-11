# Unified run entry — 162

`./run.sh OUTDIR DURATION_SECONDS SEED` sends each fuzz input through a controlled loopback TCP connection before passing the received RDP bytes into FreeRDP's production parser calls. A test-only length envelope preserves input boundaries and is removed before parsing. The wrapper puts copied initial seeds and generated corpus under `OUTDIR/corpus`, and records parameters, log, exit code, transport counters, and artifacts beneath `OUTDIR`.

Target scope: client-side RDP core, fast-path, update, security, and MCS parsing with bytes delivered over TCP. This verifies real TCP delivery into the parser harness, but does not implement a live RDP server, a full FreeRDP transport/session, authentication exchange, or desktop session.

Build a missing native target with the package's `./build.sh`. Entry 161 uses its pinned Jazzer.js dependencies and installs them with the existing frozen pnpm lockfile when they are absent. Docker is not part of these client/parser profiles. Existing formal-run evidence and known findings remain in `ACCEPTANCE.md`.

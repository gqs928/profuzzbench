# Unified run entry — 163

`./run.sh OUTDIR DURATION_SECONDS SEED` runs the MCS response parser with direct loopback TCP transport enabled, puts copied initial seeds and generated corpus under `OUTDIR/corpus`, and records parameters, log, exit code, and artifacts beneath `OUTDIR`.

Target scope: rdesktop client-side MCS BER connection-response parser. Each fuzz input is sent over one persistent loopback TCP connection from a controlled peer; the test-only length envelope is removed by the `iso_recv` transport callback before the original BER bytes reach `mcs_recv_connect_response`. This verifies TCP delivery into the target parser, but does not cover a live RDP server, TLS, negotiation, or a complete RDP session. The original in-process profile remains available by running the fuzzer binary without `RDESKTOP_DIRECT_TCP`.

Build a missing native target with the package's `./build.sh`. Entry 161 uses its pinned Jazzer.js dependencies and installs them with the existing frozen pnpm lockfile when they are absent. Docker is not part of these client/parser profiles. Existing formal-run evidence and known findings remain in `ACCEPTANCE.md`.

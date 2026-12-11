# Unified run entry — 180

`./run.sh OUTDIR DURATION_SECONDS SEED` delegates to the package's existing campaign script, with `OUTDIR` and the bounded duration supplied to that script. It writes the campaign parameters, fuzzer log, corpus, artifacts, and `exit-code` beneath `OUTDIR`.

Target scope: extracted production OSPFv2 authentication validation with fixed interface/key and stubbed crypto helpers; no raw-IP listener. The requested seed is forwarded to the underlying fuzzer.

Build the packaged target with `./build.sh` first when its fuzzer/toolchain output is missing. This profile uses the package's pinned host-side build inputs and does not require a Docker image. Formal evidence and known scope limits remain in `ACCEPTANCE.md`.

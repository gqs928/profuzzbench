# Unified run entry — 157

`./run.sh OUTDIR DURATION_SECONDS SEED` runs the existing host-side client/parser harness with a bounded libFuzzer budget. The entry writes `run-parameters.txt`, `run.log`, `exit-code`, `corpus/`, and `artifacts/` beneath `OUTDIR`. It passes the requested seed to libFuzzer and reads only the initial inputs under `seeds/initial`.

Target scope: libFuzzer client harness with a scripted per-input loopback cleartext HTTP peer; no listener.

Build the packaged native target with `./fuzz/build.sh` when the checked-in fuzzer is absent or stale. This profile uses the package's locked source and host toolchain; it does not need Docker. Existing formal acceptance, corpus replay, and known-finding details remain in `ACCEPTANCE.md`.

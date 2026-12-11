# Unified run entry — 188

Run `./build.sh` to verify the locked FreeTDS 1.5.22 source archive, compile the TDS libraries with libFuzzer coverage and AddressSanitizer, and link the packaged token parser harness. Then run `./run.sh OUTDIR DURATION_SECONDS SEED`. The requested seed is passed to libFuzzer. Logs, artifacts, parameters, and a copy of the initial seed corpus are written under `OUTDIR`.

This is an in-process TDS token parser profile. It does not cover a live SQL Server, login/session state, TLS, or network transport. The formal campaign recorded 22 OOM events and retained 24 unique OOM samples; this entry keeps those findings visible.

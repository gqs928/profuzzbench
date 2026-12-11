# Unified run entry — 186

Run `./build.sh` to verify the locked NATS C 3.15.0 source archive, build the parser library with libFuzzer coverage and AddressSanitizer, and link the packaged harness. Then run `./run.sh OUTDIR DURATION_SECONDS SEED`. The requested seed is passed to libFuzzer. Logs, artifacts, parameters, and a copy of the initial seed corpus are stored under `OUTDIR`.

This is an in-process NATS control-line parser profile. It does not cover a live server, connection/session state, TLS, or network transport. The formal campaign recorded six LeakSanitizer events; they remain findings and are not filtered by this entry.

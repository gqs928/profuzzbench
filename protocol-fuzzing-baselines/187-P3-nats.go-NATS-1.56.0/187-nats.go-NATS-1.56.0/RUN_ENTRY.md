# Unified run entry — 187

Run `./run.sh OUTDIR DURATION_SECONDS SEED`. `./build.sh` verifies and extracts the included nats.go 1.56.0 source archive and installs the packaged Go fuzz target. The run stores its log, parameters, exit code, Go build cache, and fuzz corpus cache under `OUTDIR`. Go modules use the selected Go installation's module cache by default; set `GOMODCACHE` to choose another location.

The requested seed is recorded; Go's native fuzz engine does not expose an RNG seed flag. This profile fuzzes the in-process NATS control-stream parser. It does not cover a live server, connection/session state, TLS, or network transport. Existing formal-run evidence remains in `ACCEPTANCE.md`.

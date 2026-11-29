# gRPC-Java HTTP/2 metadata parser baseline

This package targets gRPC-Java 1.85.1 metadata and trailer parsing through
`InternalMetadata`, `Metadata`, `Status`, and `GrpcUtil.TIMEOUT_KEY`. It does
not claim to exercise Netty's HTTP/2 frame decoder or a complete RPC handshake.

The synthetic seeds encode one metadata key and value as `key-NUL-value`.
Cases cover the gRPC timeout, status, and message fields, plus binary and ASCII
metadata boundaries. They are generated from the protocol grammar and the
implementation APIs, not from captured traffic, credentials, or server state.

## Rebuild and run

Use the Java runtime and Eclipse compiler versions recorded in
`BUILD-LOCK.txt`. From this directory, run:

```sh
./build.sh
python3 replay-corpus.py seeds/corpus/*
./run-formal.sh
```

The Jazzer campaign is configured for 1,801 seconds with explicit colon-separated dependency jars on `--cp`, `--instrumentation_includes=io.grpc.**`, and JaCoCo coverage export (`--coverage_report` / `--coverage_dump`). Its log, timing, exit code, coverage report, discovered inputs, and crash artifacts are written below `results/formal-1801s/`. Replay starts a fresh JVM for each seed.

Build, replay, and fuzz commands run through `run-limited.sh`: a low-priority
systemd scope capped at 10% of one CPU, with a 768 MiB memory high limit and a
900 MiB hard limit. If a user systemd manager is unavailable, the wrapper stops
instead of running without limits.

The source archive and its parser-specific harness are included alongside the
locked dependency jars. Results and compiled classes are generated when the
commands run and are not part of the source baseline.

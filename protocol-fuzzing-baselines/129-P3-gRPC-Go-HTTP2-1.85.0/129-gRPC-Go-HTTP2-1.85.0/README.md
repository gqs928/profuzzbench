# gRPC-Go HTTP/2 metadata parser baseline

This package targets gRPC-Go v1.85.0's metadata and trailer value parsers in
`internal/transport/http_util.go`: `decodeMetadataHeader`, `decodeTimeout`,
and `decodeGrpcMessage`. It calls the upstream functions directly and does not
claim to exercise a full HTTP/2 connection, HPACK decoder, or RPC server.

The deterministic seed cases are synthetic `key-NUL-value` byte strings built
from the HTTP/2 and gRPC field grammars and the implementation's parser
boundaries. Two extra cases exercise the harness's empty-input and missing-
separator paths. They contain no captured traffic, credentials, or server state.
The seed files use Go's native `go test fuzz v1` encoding; the manifest records
the corresponding raw-byte SHA-256, while `seeds/SHA256SUMS` verifies the
encoded files themselves.

## Rebuild and run

Use Go 1.26.11 (`GOTOOLCHAIN=local`) and Python 3. Run these commands from this
directory, setting `GO` to the Go binary if it is not on `PATH`:

```sh
./prepare-source.sh
./build.sh
python3 replay-corpus.py seeds/corpus/*
./run-formal.sh
```

The formal campaign is single-worker and runs for 1,801 seconds. It writes the
Go test log, timing, exit code, and package coverage profile below
`results/formal-1801s/`. Coverage here is Go's package coverage; it is not
libFuzzer `cov`/`ft` or sanitizer coverage.

Build, replay, and fuzz commands run through `run-limited.sh`: a low-priority
systemd scope capped at 10% of one CPU, with a 768 MiB memory high limit and a
900 MiB hard limit. If a user systemd manager is unavailable, the wrapper stops
instead of running without limits. `GOMAXPROCS=1` alone does not cap CPU use.

The build lock records source/toolchain versions and hashes. `results/` and
temporary module/build caches are generated when the commands run and are not
part of the source baseline.

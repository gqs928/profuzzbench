# 129 — gRPC-Go HTTP/2 metadata fuzzing

This package drives gRPC-Go 1.85.0's metadata, timeout, and message parsers with real HTTP/2 frames over a loopback TCP connection.

## Contents

- `upstream/grpc-go-1.85.0-source.tar.gz`: pinned source snapshot; its SHA-256 is recorded in `BUILD-LOCK.txt`.
- `seeds/`: 34 deterministic, synthetic Go fuzz corpus inputs and their manifest; the completed formal run's 246-input final corpus is exported under `seeds/final-corpus/` (34 baseline inputs plus 212 generated inputs).
- `grpc_metadata_fuzz_test.go`: network fuzz target and an independent direct TCP probe.
- `run.sh`, `run-formal.sh`, `run-limited.sh`, `prepare-source.sh`: reproducible entry scripts.
- `ACCEPTANCE.md` and `results/`: short and formal run records, including interrupted attempts.

## Run

Extract the source archive into `source/grpc-go-1.85.0/`, then run:

```sh
GO=/path/to/go ./run.sh results/run-30m 1800 1
```

Set `GRPC_GO_SOURCE` if the source tree is elsewhere. The Go module cache must contain the versions pinned by `go.mod` and `go.sum`. The Go fuzz engine has no explicit RNG seed option; the requested seed is retained as run metadata.

Each case is HPACK-encoded into an HTTP/2 HEADERS frame, transmitted to the local TCP peer, decoded there, and passed to the gRPC-Go parser helpers. A fuzz case returns only after the peer writes an RST_STREAM acknowledgement. The scope is the HTTP/2 metadata parser path, not a complete RPC service or the entire gRPC transport state machine.

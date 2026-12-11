# Unified run entry — 129

Run `./run.sh OUTDIR DURATION_SECONDS SEED` from this package root after placing the upstream source at `source/grpc-go-1.85.0` (or setting `GRPC_GO_SOURCE`) and installing Go plus the pinned module dependencies. `prepare-source.sh` installs the fuzz target and 34 synthetic seed cases under the upstream package's native fuzz corpus directory.

Each fuzz input becomes an HTTP/2 HEADERS block with `grpc-timeout` and a fuzz-selected metadata header, sent over a loopback TCP connection. The target-side reader decodes HPACK and invokes gRPC-Go 1.85.0's `decodeMetadataHeader`, `decodeTimeout`, and `decodeGrpcMessage`. The client waits for a target RST_STREAM acknowledgement before the fuzz case returns. The independent probe records connection, byte, frame, parser-call, and socket-error counts. This entry measures the HTTP/2 metadata/trailer parser path; it does not implement a full RPC service or exercise the complete gRPC transport state machine.

Go's `testing` fuzz runner has no user-controlled RNG seed flag, so the requested seed is recorded in `OUTDIR/run-parameters.txt`. A successful short check must show all 34 packaged baseline inputs processed, `now fuzzing`, nonzero execution counts, a passing direct TCP probe, and exit code 0. `run-formal.sh` also saves the corpus replay and coverage outputs after the requested fuzz duration.

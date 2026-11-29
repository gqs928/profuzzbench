# Acceptance record

| Gate | Evidence | Result |
|---|---|---|
| Current stable implementation | Official gRPC-Go v1.85.0 source archive (`upstream/grpc-go-v1.85.0.tar.gz`, SHA-256 `a799ac1d5ee71ee29379bb751f07f9dec620e0e0e31ad66bf35befdca41c81dd`) | Pass |
| Parser identity and scope | Upstream `internal/transport/http_util.go` (`decodeMetadataHeader`, `decodeBinHeader`, `decodeTimeout`, `timeoutUnitToDuration`, `decodeGrpcMessage`, `decodeGrpcMessageUnchecked`) via `fuzz/grpc_metadata_fuzz_test.go` | Pass |
| Build & binary integrity | `./build.sh` with Go 1.26.11 (`GOTOOLCHAIN=local`, `GOMAXPROCS=1`); `results/transport.test` SHA-256 verified | Pass |
| Deterministic initial corpus | 30 synthetic `go test fuzz v1` fixtures; `seeds/SEED-MANIFEST.json` and `seeds/SHA256SUMS` (30/30) | Pass |
| Initial seed replay | `python3 replay-corpus.py seeds/corpus/*` (`results/replay-initial.log`): 30/30 fresh-process replay (20 accepted, 10 rejected, 0 infrastructure errors) | Pass |
| Short preflight | 10s Go fuzz preflight (`results/preflight-10s/fuzz.log`): 6,053 execs, 14 new interesting (total 44), exit 0; separate `-coverprofile` replay verified 1.9% package / 85.7%–100.0% target function statement coverage | Pass |
| Formal run | 1,801s Go fuzz campaign (`results/formal-1801s/fuzz.log`, 2026-11-25T10:42:23Z to 11:12:33Z): 1,801.195s elapsed, 2,204,179 execs, 170 new interesting (total 200), exit 0, 0 crash artifacts | Pass |
| Final corpus replay | `python3 replay-corpus.py results/formal-1801s/final-corpus/*` (`results/replay-final.log`): 200/200 fresh-process replay (54 accepted, 146 rejected, 0 infrastructure errors) | Pass |
| Target-function source coverage | Post-fuzz `go test -run=^FuzzGrpcMetadataAndTimeoutParser$ -coverprofile=coverage.out` (`results/formal-1801s/target-function-coverage.txt`): `decodeBinHeader` 100.0%, `decodeMetadataHeader` 100.0%, `timeoutUnitToDuration` 100.0%, `decodeTimeout` 100.0%, `decodeGrpcMessage` 85.7%, `decodeGrpcMessageUnchecked` 100.0%; package `internal/transport` 1.9% | Pass |

This target exercises gRPC-Go v1.85.0 metadata/trailer/timeout/message helper parsers in `internal/transport/http_util.go` without running a live HTTP/2 server, HPACK decoder, or RPC transport loop. Package-wide statement coverage (1.9%) reflects the denominator of the entire `internal/transport` package.

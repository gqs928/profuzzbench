# Acceptance record

| Gate | Evidence | Result |
|---|---|---|
| Current stable implementation | Official gRPC-Java 1.85.1 source archive (`upstream/grpc-java-v1.85.1.tar.gz`, SHA-256 `67436b0b6666cd928dc6b7f32c738fce63c2b1b98984dbf351049af5203a853c`) and locked 1.85.1 jars (`lib/SHA256SUMS`) | Pass |
| Parser identity and scope | Official 1.85.1 `Metadata`, `InternalMetadata`, `Status`, and `GrpcUtil.TIMEOUT_KEY` exercised via `io.grpc.GrpcJavaMetadataFuzzer` | Pass |
| Build verification | `./build.sh` with Eclipse ECJ 3.46.100 on OpenJDK 25.0.4-ea (`results/classes/`) | Pass |
| Deterministic initial corpus | 35 synthetic `key-NUL-value` fixtures; `seeds/SEED-MANIFEST.json` and `seeds/SHA256SUMS` (35/35) | Pass |
| Initial seed replay | `python3 replay-corpus.py seeds/corpus/*` (`results/replay-initial.log`): 35/35 fresh-JVM replay (28 accepted, 7 rejected, 0 infrastructure errors) | Pass |
| Short preflight | 15s Jazzer preflight (`results/preflight-15s/fuzz.log`): 69,376 runs, 4,336 exec/s, `cov: 286 ft: 418`, peak RSS 489 MiB, exit 0, 0 crash artifacts | Pass |
| Formal run | 1,801s Jazzer campaign (`results/formal-1801s/fuzz.log`, 2026-11-25T11:21:31Z to 11:52:30Z): 1,802s elapsed, 38,218,274 runs, 21,208 exec/s, `cov: 286 ft: 423`, 396 new units added (reduced corpus 75 / 2,334 B; 123 corpus files on disk), peak RSS 500 MiB, exit 0, 0 crash artifacts | Pass |
| Final corpus replay | `python3 replay-corpus.py results/formal-1801s/corpus/*` (`results/replay-final.log`): 123/123 fresh-JVM replay (101 accepted, 22 rejected, 0 infrastructure errors) | Pass |
| Target coverage report | Jazzer `--coverage_report` (`results/formal-1801s/coverage-report.txt`): `GrpcJavaMetadataFuzzer.java` 100.00% branches (22/22) / 97.37% lines (37/38); `Metadata.java` 40.77% branches (53/130) / 46.10% lines (136/295); `Status.java` 44.58% branches (37/83) / 56.02% lines (93/166); `InternalMetadata.java` 25.00% branches (3/12) / 28.57% lines (4/14). `GrpcUtil.java` reports `0/298` because inner class `GrpcUtil$TimeoutMarshaller` shares the outer source filename in `--coverage_report` even though the `TIMEOUT_KEY` branch in `GrpcJavaMetadataFuzzer` reached 100% | Pass |

This target exercises gRPC-Java 1.85.1 metadata, timeout, and status marshallers in-process; it does not exercise Netty HTTP/2 frame decoding, TLS, or full RPC transport handshakes.

# Acceptance record

| Gate | Evidence | Result |
|---|---|---|
| Current stable implementation | Official gRPC Core v1.85.0 source archive (`upstream/grpc-v1.85.0.tar.gz`, SHA-256 `78d933f81e66d88c9f7a5ac419aa929691ef62b61d32a92f69c16aabf21ffabe`) | Pass |
| Parser identity and scope | Upstream `test/core/transport/chttp2:hpack_parser_fuzzer` (`grpc_core::HPackParser`) with `config_vars` fixed to empty `FuzzConfigVars` and `TEST_SRCDIR`/`TEST_WORKSPACE` seed loading | Pass |
| Build & binary integrity | `./build.sh` with `--config=fuzztest --per_file_copt=fuzztest/.*@-O2 --jobs=1` and LLD 21.1.8; `results/bin/hpack_parser_fuzzer` SHA-256 verified | Pass |
| Deterministic initial corpus | 22 synthetic protobuf `hpack_parser_fuzzer::Msg` fixtures; `seeds/SEED-MANIFEST.json` and `seeds/SHA256SUMS` (22/22) | Pass |
| Initial seed replay | `python3 replay-corpus.py seeds/corpus/*.pb` (`results/replay-initial.log`): 22/22 passed in fresh processes, 0 failed | Pass |
| Short preflight | 15s FuzzTest preflight (`results/preflight-15s/fuzz.log`): 3,392 runs, 8,015 edges covered, corpus 307, exit 0 | Pass |
| Formal run | 1,801s FuzzTest campaign (`results/formal-1801s/fuzz.log`, 2026-11-25T09:47:06Z to 10:17:08Z): 327,572 runs, 8,367/758,435 edges, FuzzTest corpus size 1,140 (1,138 files written to `fuzztest-output`), max stack 64,016 bytes, exit 0 | Pass |
| Final corpus replay | `FUZZTEST_REPLAY=results/formal-1801s/fuzztest-output` (`results/replay-final-fuzztest.log`): 1,138/1,138 inputs loaded and passed, 0 ignored, exit 0 | Pass |
| Target-file source coverage | `llvm-cov-21` replay of final corpus + initial seeds (`results/coverage/target-source-coverage.txt`): `hpack_parser.cc` 86.11% functions, 70.07% lines, 64.84% regions, 60.23% branches; `hpack_parse_result.cc` 100.00% functions, 66.45% lines; `hpack_parser_table.cc` 73.68% functions, 58.28% lines | Pass |
| Crashes, hangs, sanitizer findings | `results/formal-1801s/artifacts` empty; 0 ASan/Sanitizer failures or timeouts | Pass |

This target exercises `grpc_core::HPackParser` in-process on serialized `hpack_parser_fuzzer::Msg` inputs with `config_vars` fixed to default empty configuration. It does not exercise live TCP/HTTP2 socket transport, global experiment/tracer/DNS-resolver variations, or end-to-end RPC handshakes.

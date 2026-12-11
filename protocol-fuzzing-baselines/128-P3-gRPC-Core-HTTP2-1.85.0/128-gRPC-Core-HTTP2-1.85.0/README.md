# gRPC Core HTTP/2 HPACK parser benchmark — 1.85.0

This package targets the latest stable gRPC Core C/C++ release **1.85.0** and its upstream `grpc_core::HPackParser` FuzzTest target. The official source archive is in `upstream/`; its SHA-256 and all build pins are recorded in `BUILD-LOCK.txt`.

The input is the target's structured protobuf `hpack_parser_fuzzer::Msg`, containing HTTP/2 header-block fragments, segment boundaries, frame flags, and parser limits. It is not a raw HPACK byte stream: each seed is serialized `Msg` data read by the upstream target's structured domain. The parser implementation and message-to-parser loop are unchanged. The patch adds the seed provider, a runfiles data dependency, and a one-input replay test; it also fixes `config_vars` to the empty value for this parser-specific target. The target exercises HPACK parsing inside an in-process Core test, not a network server or complete HTTP/2 RPC.

For this parser-specific profile, the `config_vars` field is fixed to an empty message while the HTTP/2 frame and parser fields remain arbitrary. This excludes unrelated process-wide experiments, tracer, and DNS-resolver variation; results therefore describe the parser under default global configuration only.

Prepare and build with `./build.sh`; it saves the executable under `results/bin/`. Replay individual seeds directly with `python3 replay-corpus.py seeds/corpus/*.pb`. Start the formal campaign with `./run-formal.sh [new-results-directory]`. The target seeds derive from RFC 7541 HPACK representations and gRPC Core's own parser controls; per-fixture reasons and hashes are in `seeds/SEED-MANIFEST.json`.

Build, replay, and fuzz commands run through `run-limited.sh`: a low-priority systemd scope capped at 60% of one CPU (15% of the 4-core host), with a 1280 MiB memory high limit and a 1600 MiB hard limit. If a user systemd manager is unavailable, the wrapper stops instead of running without limits. Bazel's single-job setting limits parallelism but does not cap a compiler process by itself; `--per_file_copt=fuzztest/.*@-O2` ensures FuzzTest's own instrumentation runtime inlines `std::atomic` / helper calls so they do not resolve to SanitizerCoverage-instrumented COMDAT symbols from `-O0` translation units.

FuzzTest uses its own structured seed provider and output directory. The upstream `--config=fuzztest` enables ASan and SanitizerCoverage across the target dependency graph except FuzzTest, GoogleTest, and GoogleMock. Its edge/corpus statistics are engine feedback, not source-line coverage. Framework lessons belong in the central `基准化经验库.md`, not in this package.

This host's GNU ld 2.46.50 crashed inside libbfd while linking protobuf's `protoc-gen-cpp`; the scripts use the included LLD 21.1.8 binary instead. The first failed build log is preserved under `results/build-first-attempt-gnu-ld.log`.

## TCP direct-drive supplement

`./build-direct-tcp.sh` builds a separate FuzzTest entry that sends each generated raw input through a loopback TCP client/server pair, then extracts HTTP/2 HEADERS and CONTINUATION frame payloads and calls the same upstream `grpc_core::HPackParser`. Run a bounded preflight with `./run-direct-tcp.sh [output-directory] [seconds]`; the default is five seconds. This is network-delivered input to the HPACK parser and does not claim a complete gRPC RPC session or exercise gRPC Core's normal HTTP/2 transport state machine. The original 1,801-second formal run remains valid evidence for the original in-process structured parser target only. The TCP supplement has its own build binary, counters, preflight evidence, and separate 30-minute campaign because the prior formal run does not cover that path.


## Standard direct-drive entry

Use `./run.sh OUTDIR DURATION_SECONDS SEED` for the loopback TCP HPACK parser path. The wrapper builds the direct-TCP target if needed. It records `SEED` in run metadata; the current upstream FuzzTest binary exposes no seed CLI option in this harness, so the runtime controls its own PRNG seed.

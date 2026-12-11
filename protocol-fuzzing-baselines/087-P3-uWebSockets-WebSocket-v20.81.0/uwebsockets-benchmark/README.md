# uWebSockets v20.81.0 — WebSocket frame parser baseline

This profile builds the upstream libFuzzer harness `fuzzing/WebSocket.cpp` from the pinned `v20.81.0` tag and its exact pinned uSockets submodule commit. It calls uWebSockets' `WebSocketProtocol::consume()` parser in-process under AddressSanitizer and libFuzzer; it does not open a socket, parse HTTP Upgrade, or run application callbacks. The upstream `helpers.h::makeChunked()` consumes one-byte chunk-length markers from the fuzz input and passes the following bytes to the parser. Generated files therefore encode RFC 6455 frame streams with these control markers; the manifest records both fuzz-file and parser-payload hashes.

Build and run a reproducible short smoke:

```sh
docker build -t uwebsockets-benchmark:20.81.0 .
docker run --rm -v "$PWD:/work/uwebsockets-benchmark" -w /work/uwebsockets-benchmark \
  uwebsockets-benchmark:20.81.0 bash build.sh
docker run --rm -v "$PWD:/work/uwebsockets-benchmark" -w /work/uwebsockets-benchmark \
  uwebsockets-benchmark:20.81.0 bash run-benchmark.sh 1800 formal-30m
```

Run the formal 30-minute campaign:

```sh
./run-benchmark.sh 1800 formal-30m
```

The source archive and uSockets source are locked by SHA-256. The corpus preserves the upstream WebSocket regression input from the exact `seed-corpus` submodule commit and adds deterministic RFC 6455 frame streams covering client masking, data and control opcodes, fragmentation, extended lengths, invalid bits, and truncation. `seeds-manifest.json` lists every file hash, encoded chunk lengths, decoded parser-payload hash, and provenance. The parser inputs are frame-level payloads, not complete HTTP handshakes. Accepted run statistics, corpus replay, excluded attempts, and build constraints are in `ACCEPTANCE.md` and `BUILD-DIAGNOSTICS.md`.

This target reports libFuzzer counters (`cov`, `ft`, executions, corpus units) and ASan findings. They do not represent whole-service or source-line coverage. Framework experience is recorded only in the central `基准化经验库.md`.

## Standard run entry

Build and run the existing smoke with `./build.sh`, then use `./run.sh OUTDIR DURATION_SECONDS SEED`. For example: `./run.sh ./results/run-30m 1800 1`. The seed is passed to libFuzzer; the target remains the in-process WebSocket parser.

## Loopback TCP direct-drive profile

`build-direct-network.sh` compiles the pinned uWebSockets/uSockets sources with AddressSanitizer and a libFuzzer harness. The harness starts the actual uWebSockets server on `127.0.0.1`, performs an RFC 6455 HTTP Upgrade for each input, decodes the upstream `makeChunked` input envelope, and sends the resulting frame bytes over TCP. The runner requires completed Upgrade callbacks, message callbacks, and fuzzer executions. Use `./run-direct-network-smoke.sh OUTDIR SECONDS SEED`; this network-service profile complements the in-process `WebSocketProtocol::consume()` baseline above.

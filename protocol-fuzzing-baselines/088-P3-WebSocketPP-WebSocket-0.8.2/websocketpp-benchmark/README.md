# WebSocket++ 0.8.2 — HTTP Upgrade and WebSocket parser baseline

This profile targets the pinned WebSocket++ 0.8.2 `hybi13` server processor. The in-process harness feeds an HTTP request into WebSocket++'s own request parser, validates WebSocket Upgrade handshakes, calls `process_handshake`, then incrementally feeds any remaining masked client frames into the same processor. It keeps the 16,000,000-byte message-size limit used in the upstream processor test configuration, with fuzzer inputs capped at 64 KiB. It is compiled with libFuzzer and AddressSanitizer.

Build and smoke-test in the provided Ubuntu 26.04 image:

```sh
docker build -t websocketpp-benchmark:0.8.2 .
docker run --rm -v "$PWD:/work/websocketpp-benchmark" -w /work/websocketpp-benchmark \
  websocketpp-benchmark:0.8.2 bash build.sh
docker run --rm -v "$PWD:/work/websocketpp-benchmark" -w /work/websocketpp-benchmark \
  websocketpp-benchmark:0.8.2 bash run-benchmark.sh 1800 formal-30m
```

Run the formal 30-minute campaign with `./run-benchmark.sh 1800 formal-30m`.

The corpus starts valid cases with a complete HTTP/1.1 Upgrade request using RFC 6455's sample key and follows it with masked client frames. Other files cover invalid methods/versions, missing headers, frame opcodes, masking, fragmentation and length boundaries. The raw upstream `test/processors/hybi13.cpp` fixture is included in `harness/` as a review reference; `seeds-manifest.json` records generated seed hashes and rationale. The harness catches only WebSocket++'s documented `http::exception` around request parsing, because malformed requests are normal parser rejections; sanitizer failures and unrelated exceptions remain visible. Build smoke and formal runs use copied manifest-listed corpora, never the canonical `seeds/` directory. This parser-level target doesn't open a network listener or test application callbacks/TLS. Its libFuzzer `cov` and `ft` values are counters, not source-line coverage. See `BUILD-DIAGNOSTICS.md` for the excluded first smoke and fix.

Framework experience is recorded only in the central `基准化经验库.md`.

The first smoke exposed that WebSocket++ reports malformed HTTP syntax by throwing its documented `websocketpp::http::exception`; the harness catches only that expected rejection type at the request-parser boundary. The exact excluded initial smoke is retained under `results/diagnostics/`. Smoke, preflight and formal stages all use manifest-checked copied corpora so mutations cannot alter canonical seeds. See `ACCEPTANCE.md` and `BUILD-DIAGNOSTICS.md`.

## Standard run entry

Build and run the existing smoke with `./build.sh`, then use `./run.sh OUTDIR DURATION_SECONDS SEED`. For example: `./run.sh ./results/run-30m 1800 1`. The seed is passed to libFuzzer; the target remains the in-process WebSocket++ parser.

## Loopback TCP direct-drive profile

`./build-direct-network.sh` and `./run-direct-network-smoke.sh OUTDIR SECONDS` exercise the actual WebSocket++ server over loopback TCP. The build uses Boost.Asio headers compatible with WebSocket++ 0.8.2; set `BOOST_INCLUDE_DIR` when they are outside `/usr/include`. The runner requires nonzero HTTP request, WebSocket Upgrade, message callback, and libFuzzer execution counts. This profile is distinct from the in-process parser baseline above.

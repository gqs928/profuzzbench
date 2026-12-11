# libwebsockets 5.0.0 — WebSocket server benchmark

This profile pins the upstream `v5.0.0` source tag and benchmarks its own `test-server` with the built-in `dumb-increment-protocol` WebSocket handler. The server is compiled with AddressSanitizer. Each input is an HTTP/1.1 Upgrade request followed by one or more client-to-server RFC 6455 frames, sent over TCP to a fresh loopback connection. The accepted 1,800-second run, per-input replay, metrics, and scope limits are documented in `ACCEPTANCE.md`; the exact tested executables are retained in `artifacts/bin/`.

The official `v5.0.0` source archive and AFLNet source archive are locked by SHA-256 in `source-lock.json`. Build and generate the reproducible corpus with:

```sh
docker build -t libwebsockets-benchmark:5.0.0 .
docker run --rm -v "$PWD:/work/libwebsockets-benchmark" -w /work/libwebsockets-benchmark \
  libwebsockets-benchmark:5.0.0 bash build.sh
docker run --rm -v "$PWD:/work/libwebsockets-benchmark" -w /work/libwebsockets-benchmark \
  libwebsockets-benchmark:5.0.0 bash run-benchmark.sh 1800 formal-30m
```

Run the smoke plus a formal 30-minute campaign with:

```sh
./run-benchmark.sh 1800 formal-30m
```

The seed manifest records the exact bytes and hash of each generated input. Valid frames use a deterministic client mask; malformed cases target reserved bits/opcodes, fragmented control frames, incorrect masking, and truncated extended lengths. The handshake and WebSocket control semantics are verified by `protocol-smoke.py`, including the `101` response, `Sec-WebSocket-Accept`, negotiated subprotocol, and a `1001` Close frame after the upstream `closeme\n` command.

AFLNet runs in dumb mode with its built-in HTTP response parser and state feedback. It sees HTTP Upgrade/error response states; this pinned AFLNet build does not classify WebSocket frame payloads as their own response states, and the separate service process does not expose an AFL edge bitmap. The report therefore does not claim target-code coverage or full WebSocket state feedback. The scope covers the server's HTTP Upgrade and WebSocket frame handling paths reached by the included streams. TLS and other built-in application protocols are excluded.

The server binds to the container's `lo` interface. During preflight, passing the numeric bind address `-i 127.0.0.1` triggered a reproducible ASan stack-buffer-overflow in the upstream v5.0.0 interface-to-sockaddr conversion before any test input was sent; five fresh-process replays reproduced it. That diagnostic is preserved in `results/preflight/diagnostics-numeric-bind/`. The formal campaign uses `-i lo`, which keeps the listener on loopback and passes the real handshake/frame smoke without patching upstream code. The numeric-address startup issue is reported separately from fuzz-input findings.

Framework experience for this case is summarized only in the central `基准化经验库.md`; no per-protocol experience entry is duplicated here.

## Standard run entry

Build with `./build.sh`, then use `./run.sh OUTDIR DURATION_SECONDS SEED`. For example: `./run.sh ./results/run-30m 1800 123`. AFLNet's `-s` option selects an algorithm; it is not an RNG seed. The wrapper keeps the accepted profile's algorithm 3 and records the requested seed in `run-parameters.txt`, because this AFLNet build exposes no user RNG-seed option. It waits for the initial seed dry-run to finish before counting the requested active fuzz time.

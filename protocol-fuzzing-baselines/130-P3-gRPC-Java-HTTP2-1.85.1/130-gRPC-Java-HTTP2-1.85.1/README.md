# gRPC-Java HTTP/2 metadata direct-drive benchmark

Target: gRPC-Java 1.85.1. The fuzzer sends an HTTP/2 preface, SETTINGS, HEADERS and gRPC DATA over a real loopback TCP socket to an embedded gRPC-Java Netty server. Fuzz bytes are carried in `x-fuzz-bin` metadata. A server interceptor invokes the target metadata parser and counts each call.

## Reproduce

Requires Bash, Python 3, Java, and a JDK compiler (`javac` or the `jdk.compiler` module). Dependencies are pinned in `direct-tcp/lib/` and checked by `fetch_deps.py`.

```sh
./direct-tcp/build.sh
./run.sh results/manual-30m 1800 130
```

The runner applies a four-hour hard ceiling, records parameters and timestamps, runs Jazzer for the requested engine duration, saves crash artifacts and coverage, then replays every persisted corpus file through the same HTTP/2 path. It accepts only a complete requested duration, nonzero connection/parser activity, zero socket errors, and one parser call per replayed corpus file.

See `ACCEPTANCE.md` for this run's results and diagnostics.

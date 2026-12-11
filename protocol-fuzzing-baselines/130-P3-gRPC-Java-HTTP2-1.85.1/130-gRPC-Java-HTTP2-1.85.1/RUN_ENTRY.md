# Run entry

`./run.sh OUTDIR DURATION_SECONDS SEED` is the package-level entry. It delegates to `direct-tcp/run.sh`, which builds the Java harness and invokes Jazzer against an embedded gRPC-Java 1.85.1 Netty service. Each input is sent in an HTTP/2 HEADERS block as the binary metadata value `x-fuzz-bin`, so the value must pass through Netty's HTTP/2 transport and gRPC metadata decoding before the interceptor calls `GrpcJavaMetadataFuzzer.parseOne`.

Use an empty output directory. The run writes a copied mutable corpus, fuzz log, coverage data, artifacts, start/end timestamps, exit code and completion status, then performs fresh-process replay of every corpus file.

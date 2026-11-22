# #98 Eclipse Californium CoAP 3.14.0 acceptance

## Scope and version

The baseline targets Californium 3.14.0, the latest stable release checked on 2026-11-17. Upstream's 4.0.0-M6 is a milestone prerelease and was not selected. The fuzz entry point is `UdpDataParser.parseMessage(byte[])`, invoked offline by Jazzer 0.30.0 with JVM bytecode coverage and a libFuzzer engine. This measures UDP CoAP datagram parsing only; it does not measure sockets, DTLS, CoAP-over-TCP/TLS, or client/server state.

Upstream version references: [Californium releases](https://github.com/eclipse-californium/californium/releases).

## Formal run

- Container: `californium-98-formal` (`a687bf9e7bce472cdd51b8a2f96d5743e9e4441259736d94258718851e549a26`)
- Image: `sha256:8af3c29c407a2546d3869db9d52d0a14ba7e7d4184aa773d2b20c8ab6a36a24d` (`californium-coap-benchmark:3.14.0-patched`)
- Base image: `sha256:d5e5edb57e313a41d97ad1b182f655d39e9e9528dca7dc2f6b05dd945836429b` (`californium-coap-benchmark:3.14.0`)
- Isolation: Docker network `none`, 1 CPU, 3 GiB memory, no swap beyond the memory limit
- Container start/end: 2026-11-17 13:55:43.916 UTC to 14:25:49.939 UTC
- Jazzer's measured run: 1,801 seconds; runner monotonic interval: 1,804.947 seconds
- Fuzzer exit: 0; corpus replay exit: 0; artifact replay exit: 0
- Fuzzer totals: 50,286,296 executions, 27,921 average executions/second, 890 MiB peak RSS, 3,538 new units; 384 corpus files after the run
- Seed replay: 8/8 inputs passed. Post-run replay: 384/384 completed, with one instance of each narrowly classified parser rejection and zero unclassified failures. Artifact replay: no crash artifacts.

The fuzzer observed and counted two known parser-rejection shapes: Code=0 with payload and Request/Response Block1/Block2 payload larger than its encoded block size. The classifier is limited to those exact validated cases; other unchecked exceptions still fail the target. The five representative malformed inputs were replayed five times each, all as the expected rejection categories, and are preserved under `results-user/known-input-rejections/`.

## Build and reproducibility notes

The portable `Dockerfile` source build was prepared, but the Ubuntu package download stalled in this environment. The formal image was built incrementally from the already-built same-version base image using `Dockerfile.localpatch`. The exact source archive, Jazzer archive, dependency JARs, target class hashes, package inventory, base image ID, and formal image ID are preserved in `results-user/californium-98-formal/`. The portable recipe should be retried in a stable build network before claiming a clean-room rebuild; this does not change the successful formal run result.

All earlier preflight attempts and their diagnostics remain under `results-user/`; they are not included in the formal-run totals. This package contains the seeds and benchmark artifacts, but does not contain the central automation-framework experience library, which is maintained separately in the bundle.

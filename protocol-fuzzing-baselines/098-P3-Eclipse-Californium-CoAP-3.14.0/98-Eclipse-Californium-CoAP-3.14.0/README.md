# #98 Eclipse Californium CoAP baseline

The target version is 3.14.0, the latest stable library release identified in the official upstream repository at the baseline check. Upstream also lists 4.0.0-M6, which is a milestone prerelease, so it is not treated as the stable baseline. It uses Californium's upstream `UdpDataParser.parseMessage(byte[])` API with Jazzer 0.30.0 and libFuzzer-style coverage feedback. The target is an offline UDP/datagram parser; it does not exercise CoAP-over-TCP/TLS, DTLS, sockets, or client/server state machines.

The corpus has eight standards-based datagram seeds covering core header/options, Observe, Block1, payloads, extended option lengths, and token boundaries. They are generated, not packet captures. Each seed has a checksum. The image records the exact Californium release archive, Jazzer archive digest, JDK/Maven/package versions, dependency JARs and SHA-256 manifest, and target hash. Two narrowly classified upstream `IllegalStateException` cases are counted separately: Code=0 messages with payload, and Request/Response Block1/Block2 payloads larger than the parsed block size. Classification checks the exact exception text, parsed CoAP code class, reported payload/block sizes, and encoded payload-marker boundary; all other unchecked exceptions remain fuzzer failures. The observed inputs are preserved as parser anomalies.

Build and run from this directory:

```sh
docker build -t californium-coap-benchmark:3.14.0 .
docker run --rm --network none --cpus=1 --memory=4g --memory-swap=4g \
  -v "$PWD/results:/results" californium-coap-benchmark:3.14.0 \
  /results/californium-98-formal 1800
```

During this run the portable rebuild stalled while downloading Ubuntu packages. The formal image was therefore derived from the already-built same-version image recorded in `BUILD-LOCK.txt`; `Dockerfile.localpatch` contains that local incremental step, while `Dockerfile` remains the portable source-based build recipe.

For preflight, use a separate result path and short duration. The acceptance record must distinguish parser-only coverage from full transport behavior.

# #99 libcoap CoAP baseline

The selected release is libcoap 4.3.5, shown as available on the official libcoap site. The harness calls the upstream `coap_pdu_parse(COAP_PROTO_UDP, ...)` function with a fresh PDU for every input. The library itself uses `-fsanitize=fuzzer-no-link,address,undefined`, and the harness links LLVM libFuzzer with ASan and UBSan; the build also checks for sanitizer-coverage callbacks in the shared library. This measures the offline CoAP datagram PDU parser; it does not exercise transport state, DTLS, or server resources.

The eight seeds are the same standards-based CoAP datagrams used by the Californium parser profile, enabling comparable starting inputs across independent implementations. They cover header/token, common options, Observe, Block1, payload, and extended option lengths. They are generated parser inputs rather than packet captures.

The build context includes the official `v4.3.5` source archive and its SHA-256 manifest under `source/`; the Docker build verifies that manifest before compiling, so rebuilding does not depend on a live GitHub download.

Build and run from this directory:

```sh
docker build -t libcoap-benchmark:4.3.5 .
docker run --rm --network none --cpus=1 --memory=4g --memory-swap=4g \
  -v "$PWD/results:/results" libcoap-benchmark:4.3.5 \
  /results/libcoap-99-formal 1800
```

Use a separate output path for short preflight runs. The acceptance report should state that this direct parser target excludes network/session behavior.

# BACnet4J BACnet/IP baseline

## Scope

The target runs the upstream BACnet/IP BVLC frame parser, NPDU parser, APDU decoder, and supported service decoders in process. It does not open a UDP socket or exercise device/network lifecycle behavior. `fuzz/BACnet4JFuzzer.java` invokes the same parser implementation used by `IpNetwork.IncomingMessageExecutor`; truncated packet index errors are treated as rejection because the production `IncomingRequestParser.run()` boundary catches them.

## Locked inputs

- BACnet4J tag: `v2.0.4`, commit `9ceca2b6b6df29a0066d6a6264f3fbaabbaf6539`.
- Official source archive SHA-256: `99b35060b6704f482758b4beb8f198066e46cd3fd1f21af85ba78de18cfc43e0`.
- ECJ compiler: 3.39.0, SHA-256 in `deps/SHA256SUMS.txt`.
- Jazzer: 0.30.0 Linux x86-64, SHA-256 in `deps/SHA256SUMS.txt`.
- Runtime dependencies: commons-lang3 3.0, log4j 1.2.17, and RXTX 2.1.7; checksums are in `deps/SHA256SUMS.txt`.
- Seeds: the BACnet/IP BVLC examples and NPDU/APDU examples in `seeds/`; checksums are in `seeds/SHA256SUMS.txt`.

## Build and run

Run `./build.sh` from this directory. The build uses the bundled ECJ compiler with Java 8 source/target compatibility and writes classes to `results/build/classes`.

The baseline runtime is OpenJDK 25. Jazzer instruments BACnet4J and its `org.free.bacnet4j` support classes. The formal command, run parameters, logs, final corpus, replay, and coverage report are recorded under `results/`.

## Initial observation

An initial empty-input smoke surfaced `ArrayIndexOutOfBoundsException` from the upstream queue when called below its production exception boundary. The reproducer and stack are preserved under `results/diagnostics/smoke-empty-input/`. The final target models production truncation rejection narrowly and leaves other runtime exceptions visible to Jazzer.

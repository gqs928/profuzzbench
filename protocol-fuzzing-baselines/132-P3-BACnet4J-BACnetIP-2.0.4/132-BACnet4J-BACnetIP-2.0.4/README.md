# BACnet4J BACnet/IP baseline

## Scope

The direct-drive harness starts an upstream `IpNetwork` BACnet/IP UDP listener on loopback and sends each fuzz input as a UDP datagram. The datagrams pass through production BVLC frame parsing, NPDU/APDU decoding, transport dispatch, and service handlers. Counters record UDP receive, parser completion, APDU dispatch, Who-Is handling, and successful outbound APDU sends. The listener emits Who-Is responses as BACnet/IP broadcasts; those are sent to the configured broadcast address, so the harness does not count them as replies on its separate ephemeral client socket.

`fuzz/BACnet4JFuzzer.parser-only.java` preserves the earlier in-process parser harness. Its historical 30-minute result is valid for that parser target, but does not cover the new UDP lifecycle and service-dispatch path. The direct UDP campaign and replay evidence are recorded separately under `results/direct-udp-*`.

## Locked inputs

- BACnet4J tag: `v2.0.4`, commit `9ceca2b6b6df29a0066d6a6264f3fbaabbaf6539`.
- Official source archive SHA-256: `99b35060b6704f482758b4beb8f198066e46cd3fd1f21af85ba78de18cfc43e0`.
- ECJ compiler: 3.39.0, SHA-256 in `deps/SHA256SUMS.txt`.
- Jazzer: 0.30.0 Linux x86-64, SHA-256 in `deps/SHA256SUMS.txt`.
- Runtime dependencies: commons-lang3 3.0, log4j 1.2.17, and RXTX 2.1.7; checksums are in `deps/SHA256SUMS.txt`.
- Seeds: the BACnet/IP BVLC examples and NPDU/APDU examples in `seeds/`; checksums are in `seeds/SHA256SUMS.txt`.

## Build and run

Run `./build.sh` from this directory. The build uses the bundled ECJ compiler with Java 8 source/target compatibility and writes classes to `results/build/classes`.

The baseline runtime is OpenJDK 25. Jazzer instruments BACnet4J and its `org.free.bacnet4j` support classes. Build with `./build.sh`; run the direct UDP target with `./run_fuzz.sh -max_total_time=1800 -max_len=2048 results/direct-udp-formal-30m/corpus`. Run parameters, logs, final corpus, and replay evidence are recorded under `results/`.

## Initial observation

An initial empty-input smoke surfaced `ArrayIndexOutOfBoundsException` from the upstream queue when called below its production exception boundary. The reproducer and stack are preserved under `results/diagnostics/smoke-empty-input/`. The final target models production truncation rejection narrowly and leaves other runtime exceptions visible to Jazzer.


## Standard direct-drive entry

`./run.sh OUTDIR DURATION_SECONDS SEED` reuses the Jazzer UDP service harness. It builds classes if needed, stages the checked-in seeds into a fresh corpus, and saves artifacts and run metadata under OUTDIR.

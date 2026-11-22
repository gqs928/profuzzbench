# Modbus/TCP protocol baselines #109–110

This profile builds two targets from their current stable releases and exercises them independently with the same deterministic Modbus/TCP corpus:

- #109: libmodbus 3.2.0, served by a small TCP harness linked to the upstream static library and built with AddressSanitizer and UndefinedBehaviorSanitizer.
- #110: modbus-tk 1.1.5, served through the upstream `TcpServer` API.

Both campaigns use AFLNet from the pinned ProFuzzBench snapshot and the included MODBUS adapter. The adapter splits requests by MBAP Length and reports response function or exception states. Feedback is black-box protocol-state feedback; this profile does not claim target-source coverage.

A mutation may produce a zero-byte testcase, for which the MBAP parser correctly returns zero request regions. The AFLNet integration now skips message-history updates for that testcase and still submits it to the target; the parser regression test covers the empty-input boundary.

The corpus covers FC01, FC02, FC03, FC04, FC05, FC06, FC0F, FC10, FC16, FC17, two pipelined requests, an unsupported function, an invalid MBAP length, and a truncated frame. The generator validates Protocol ID and declared lengths for complete ADUs. Malformed seeds are explicitly labelled.

The services bind only to loopback within a Docker container launched with `--network none`. The reset hook restarts the server before every testcase. Each formal run requests 1,800 mutation seconds; the measured duration, reset latencies, logs, queue replay, seed hashes, and post-run smoke check are retained as evidence.

Build the image from this directory, then run each target separately and sequentially:

```sh
docker build -t codex-benchmark-modbus:2026-11-18 .
docker run --rm --network none -v "$PWD/results/109-libmodbus:/results" codex-benchmark-modbus:2026-11-18 /opt/modbus/run.sh /results/formal 1800 libmodbus
docker run --rm --network none -v "$PWD/results/110-modbus-tk:/results" codex-benchmark-modbus:2026-11-18 /opt/modbus/run.sh /results/formal 1800 modbus-tk
```

Use fresh empty result directories for each run. Remove the image and builder cache after both baselines have been archived.

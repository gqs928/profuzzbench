# BACnet4J 2.0.4 acceptance

## Source and build

- Official tag: `v2.0.4`, commit `9ceca2b6b6df29a0066d6a6264f3fbaabbaf6539`.
- Official source archive SHA-256: `99b35060b6704f482758b4beb8f198066e46cd3fd1f21af85ba78de18cfc43e0`.
- Compiler: ECJ 3.39.0; runtime: OpenJDK 25; fuzzer: Jazzer 0.30.0.
- Runtime dependency and seed hashes are recorded in `deps/SHA256SUMS.txt` and `seeds/SHA256SUMS.txt`.
- Build with `./build.sh`; formal run settings and resource details are in `results/formal-30m/run-parameters.txt`.

## Runs and replay

The 60-second preflight completed 6,765,283 executions in 61 seconds with
`cov=850`, `ft=1041`, and no crash. The formal run completed 145,403,333 executions in
1,801 seconds (80,734 exec/s average), with final `cov=1097`, `ft=1470`, and
peak RSS of 1,907 MiB. The run ended normally with no crash artifact.

The final formal corpus contains 528 files. `results/replay-30m/replay.log`
records a successful deterministic replay of all 528 files through the same
`fuzzerTestOneInput` target entry. Jazzer `-merge=1` could not start its worker
JVM in this isolated PID environment because the worker could not attach to
the parent HotSpot VM; this replay is sample execution, not coverage merge.
The 100-run post-run smoke completed successfully; its peak RSS was 831 MiB.

## Scope and limitations

The target calls BACnet4J's in-process BVLC frame, NPDU, APDU, and service
parameter parsers through `IpNetwork.IncomingMessageExecutor`. It does not
start a UDP listener or exercise real network lifecycle/state handling. The
target models the production parser boundary for truncated input; unexpected
runtime exceptions remain visible to Jazzer. Unsupported vendor-service
messages on stderr are upstream parser outcomes. Initial integration crashes
from earlier harness configurations are retained under `results/diagnostics/`
and are not findings from the final formal run.

# BACnet4J 2.0.4 acceptance

## Source and build

- Official tag: `v2.0.4`, commit `9ceca2b6b6df29a0066d6a6264f3fbaabbaf6539`.
- Official source archive SHA-256: `99b35060b6704f482758b4beb8f198066e46cd3fd1f21af85ba78de18cfc43e0`.
- Compiler: ECJ 3.39.0; runtime: OpenJDK 25; fuzzer: Jazzer 0.30.0.
- Runtime dependency and seed hashes are recorded in `deps/SHA256SUMS.txt` and `seeds/SHA256SUMS.txt`.
- Build with `./build.sh`; formal run settings and resource details are in `results/formal-30m/run-parameters.txt`.

## Runs and replay

The earlier in-process campaign below exercises parsing but does not cover a UDP listener. The direct-drive path starts the production BACnet/IP `IpNetwork` listener on loopback, sends fuzz datagrams over UDP, and observes APDU dispatch and service handling. Its 10-second short run is recorded at `results/direct-udp-service-short-20261207/`; it is the gate for the separate direct UDP formal campaign at `results/direct-udp-formal-30m/`.

For the Who-Is probe, `who_is_handled` and `outbound_apdus_sent` count execution of the production Who-Is handler and successful BACnet/IP I-Am broadcast sends. The BACnet response is broadcast to the configured BACnet/IP broadcast endpoint, not returned to the client's ephemeral source port; therefore `responses=0` on that client socket does not negate the observed handler and send counters.

The direct UDP short run completed 4,167 iterations in 11 seconds. It recorded 4,167 UDP sends and receives, 4,167 parser starts and completions, 9 APDU dispatches, 9 Who-Is service invocations, and 9 successful outbound I-Am broadcasts; there were 0 socket errors. The fuzzed short run also completed with exit 0. A separate targeted Who-Is seed run established the response path.

The direct UDP formal campaign completed 1,801 seconds with exit 0: 312,284 iterations, `cov=1330`, `ft=1754`, 312,284 UDP sends and receives, 312,284 parser starts, 312,282 parser completions at the campaign summary point, 5,895 APDUs parsed, 589 APDUs dispatched, 215 Who-Is handlers invoked, 1,671 outbound APDUs sent, 1,456 client socket responses, 88 parser deadline misses, and 0 socket errors. The 88 deadline misses are not cleanly classified by the one-second online probe; final-corpus replay found five valid segmented Confirmed-Request samples whose missing follow-up segment invokes BACnet4J's default 20-second segment wait. All five completed within the 25-second replay allowance. Final corpus replay processed 303 files, with 303 parser starts/completions, 154 APDUs parsed, 20 dispatched, 5 Who-Is handlers, 41 outbound APDUs, 36 client responses, 5 one-second deadline misses explained by segment waits, 0 incomplete after 25 seconds, and 0 socket errors. No crash artifact or sanitizer finding appeared in the direct UDP campaign. The first direct UDP attempt without an initial corpus was interrupted and is retained separately as an incomplete diagnostic; it is excluded from these metrics.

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


## Common entry refresh — 2026-12-10

The standardized wrapper `./run.sh OUTDIR DURATION_SECONDS SEED` ran for 3 requested seconds with seed 132 and exited 0. The fuzz log records 1,290 UDP sends, 1,290 receives, and 1,290 completed upstream parser calls; 5 reached APDU dispatch and Who-Is handling, and five outbound APDUs were sent. The separate ephemeral client socket receives no broadcast I-Am replies, so `responses=0` is a harness boundary and does not negate the observed service handling. Expected upstream malformed-frame diagnostics are retained in the short log. Existing same-path UDP formal/replay evidence remains applicable.

# BACnet Stack 1.7.0 BACnet/IP baseline

The target uses the upstream libFuzzer harness in `apps/fuzz-libfuzzer`.
It directly invokes BACnet NPDU and APDU handling in process; it does not
start a BACnet/IP UDP listener and does not exercise BVLC framing or real
network I/O. The harness is stateful across inputs, as documented upstream.

The source lock and compatibility patch are recorded under `source/` and
`patches/`. Three locally authored NPDU/APDU probes are checked in under
`seeds/`. The 60-second preflight and 1,800-second formal run use the same
ASan/libFuzzer binary, 65,535-byte input ceiling, 1-second input timeout,
2,048 MiB RSS limit, and `ASAN_OPTIONS=detect_leaks=0`. LeakSanitizer is
disabled because its shutdown crashes in this restricted runner; the first
100-run diagnostic completed its fuzz loop and then showed that LSan runtime
failure. AddressSanitizer remains enabled.

Run logs, mutated corpora, and crash artifacts are retained under `results/`.
Coverage counters are libFuzzer edge counters, not network-state or protocol
state coverage. The formal result is accepted only after the run completes,
replay and smoke checks finish, and the acceptance report records all outputs.


A package-level `./run.sh OUTDIR DURATION_SECONDS SEED` delegates to the direct-drive supplement under `direct-udp/`. It sends fuzz inputs over real loopback UDP in BACnet/IP BVLC envelopes through upstream `bip_receive()` and `my_routing_npdu_handler()`. See `ACCEPTANCE-DIRECT-UDP.md`; the historical parser-only run remains separately recorded.

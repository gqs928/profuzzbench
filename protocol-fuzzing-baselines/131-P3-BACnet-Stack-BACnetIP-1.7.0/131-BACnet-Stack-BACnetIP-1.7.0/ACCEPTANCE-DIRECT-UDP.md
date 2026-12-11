# BACnet/IP direct UDP acceptance supplement

Target: BACnet Stack 1.7.0. Date: 2026-12-07.

## Direct protocol path

The new harness wraps each fuzz input in a BVLC Original-Unicast-NPDU datagram and sends it over a real loopback UDP socket to the upstream Linux BACnet/IP datalink bound on `lo`. The production `bip_receive()` receives and decodes the BVLC envelope; the resulting NPDU is passed to upstream `my_routing_npdu_handler(BIP_Net, ...)`, which dispatches to BACnet service handlers. The harness records each stage and drains replies from the client socket.

## Results

- Seed path probe: 4 requests reached UDP receive, BVLC decode, and router handler; 1 BACnet response; 0 socket errors.
- 10-second direct short run: 846,561 executions; 846,561 UDP datagrams sent, received, BVLC-decoded, and delivered to the router handler; 348,319 responses; 0 socket errors.
- Formal direct run: requested 1,800 seconds; completed 1,801 seconds; exit code 0; 48,448,425 executions; `cov=1292`, `ft=3339`; peak ASan/libFuzzer RSS 489 MiB. All 48,448,425 datagrams were sent, received, BVLC-decoded, and delivered to the target router handler; 32,643,999 BACnet responses were drained; 0 socket errors.
- Final persisted corpus: 894 files. A separately built ASan replay executable processed all 894 files over the same UDP/BVLC/router path: 894 sent, received, decoded, and handled; 635 responses; 0 socket errors.
- The direct formal run produced no crash artifact and no AddressSanitizer finding. LeakSanitizer remained disabled (`detect_leaks=0`) because the historical diagnostic under `results/diagnostic-100-runs/` failed during LSan shutdown in this runner; that pre-existing diagnostic artifact remains retained and is not attributed to this direct run.

Malformed fuzzed BACnet requests intentionally produce target diagnostic messages such as “Bad Encoding”, “Sending Reject”, and “Too full for property”. These are protocol rejection paths, not sanitizer findings. The formal log is gzip-compressed to preserve the full 3.7 GiB diagnostic output.

## Scope

This demonstrates direct local UDP/BACnet/IP ingress through the production BIP receiver and BVLC decoder into the upstream router and service handlers. It does not claim external-device interoperability, full network deployment behavior, or per-input application state reset. The previously accepted in-process 1,801-second parser profile remains available as separate evidence and is not used as a substitute for this UDP path.


## Package-level entry check (2026-12-11)

The package-root `./run.sh OUTDIR DURATION_SECONDS SEED` delegates to `direct-udp/run.sh`. The 2-second request completed in 3 seconds with 185,599 executions; all 185,599 inputs were sent, received, BVLC-decoded and dispatched to the target handler, with 52,704 responses and 0 socket errors. The matching 1,801-second UDP formal and final-corpus replay above are reused.

# Unified run entry — 167

`./run.sh OUTDIR DURATION_SECONDS SEED` runs the client PDU receive fuzzer. Each input is sent by a local mock iSCSI target over a real loopback TCP connection into upstream `iscsi_io_recv_pdu()`. The run records command settings, fuzzer log, process status, protocol counters, and artifacts under `OUTDIR`.

Target scope: open-iscsi client TCP PDU receive framing, payload length/padding checks, and opcode dispatch. This profile does not establish a full iSCSI login/session or use kernel transport.

Build the target with `./fuzz/build.sh` if the packaged executable is absent or stale. The source revision and host dependencies are pinned or described in the package metadata. These profiles do not use Docker. Existing formal-run status and limitations remain in `ACCEPTANCE.md`.

The verified direct-TCP short and formal runs are under `results/direct-tcp-short-20261208/` and `results/direct-tcp-formal-1800s-20261208/`. The direct formal run retained one nonreproducible 11-second slow-unit observation, replayed in 0 ms.

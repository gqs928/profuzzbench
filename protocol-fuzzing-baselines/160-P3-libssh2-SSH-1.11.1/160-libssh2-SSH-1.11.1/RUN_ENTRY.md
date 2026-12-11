# Unified run entry — 160

`./run.sh OUTDIR DURATION_SECONDS SEED` runs the existing host-side client/parser harness with a bounded libFuzzer budget. The entry writes `run-parameters.txt`, `run.log`, `exit-code`, `corpus/`, and `artifacts/` beneath `OUTDIR`. It passes the requested seed to libFuzzer and reads only the initial inputs under `seeds/initial`.

Target scope: libFuzzer in-process SSH client handshake over a socketpair; no listener; fork mode preserves timeout accounting.

Build the packaged native target with `./fuzz/build.sh` when the checked-in fuzzer is absent or stale. This profile uses the package's locked source and host toolchain; it does not need Docker. Existing formal acceptance, corpus replay, and known-finding details remain in `ACCEPTANCE.md`.

The accepted campaign uses `-fork=1` so individual timeout inputs can be isolated while the run continues. The documented timeout reproducer remains a finding; a successful bounded wrapper exit must not be interpreted as timeout-free acceptance.


## Direct loopback TCP peer profile

Build with `./fuzz/build_tcp_fuzzer.sh`, then run `./run-direct-tcp.sh OUTDIR DURATION_SECONDS SEED`. This uses the captured SSH server stream as peer data and exercises libssh2's client handshake over TCP. Per-input peer counters are recorded in `tcp-peer-stats.txt`; the wrapper checks that fuzzer inputs, peer connections, SSH identification banners, and sent bytes are present. The direct profile bounds each nonblocking handshake attempt to 500 ms; this does not eliminate target parser timeouts inside the library. Formal results include saved timeout inputs and an ASan KEX SEGV finding. Set `SSH2_TCP_FORK=1` to isolate timeout/crash inputs while continuing a campaign; this enables libFuzzer `-ignore_timeouts=1 -ignore_crashes=1`, and all artifacts remain in the output directory for explicit finding accounting. It is separate from the original socketpair profile and does not supersede saved timeout or crash findings.

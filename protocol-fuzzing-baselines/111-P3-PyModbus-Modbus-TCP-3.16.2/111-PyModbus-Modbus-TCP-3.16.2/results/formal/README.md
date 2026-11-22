# PyModbus 3.16.2 — Modbus/TCP baseline

This profile targets the upstream PyModbus `v3.16.2` asynchronous TCP server. The source tag is pinned to commit `21842b1eb2d3d2790d55bfbb8862b1003697488a`; the source archive hash and container build identity are recorded in `BUILD-LOCK.txt` and the acceptance evidence.

The server exposes a deterministic unit ID 1 with coil, discrete-input, holding-register, and input-register banks. The seed corpus contains valid Modbus/TCP ADUs for FC01/02/03/04/05/06/0F/10/16/17 and a pipelined write/read, plus explicitly malformed unsupported-function, invalid-length, and truncated-frame examples. The seed values and addresses follow the Modbus Application Protocol function layouts and match the configured register banks. `make-seeds.py` regenerates and length-checks each complete MBAP frame; the manifest locks every byte.

AFLNet uses the pinned ProFuzzBench snapshot with the custom MBAP parser from the #109–110 Modbus profiles. Feedback is based on response function/exception states. PyModbus is a pure Python release build and is not instrumented, so the profile makes no target source-coverage claim. The target binds only to loopback inside a `--network none` container. The reset hook restarts the server and logs per-test reset latency so each input begins with fresh datastore state.

## Build and run

```sh
docker build --pull=false -t codex-pymodbus-3.16.2:2026-11-20 .
mkdir -p results/formal
docker run --rm --network none --user "$(id -u):$(id -g)" \
  -v "$PWD/results:/results" \
  codex-pymodbus-3.16.2:2026-11-20 /opt/pymodbus-bench/run.sh /results/formal 1800
```

The campaign requests 1,800 measured mutation seconds. It retains raw AFLNet stats and queue, reset latencies, seed and source checks, pre/post protocol smoke reports, per-sample queue replay, server logs, container identity and cleanup evidence. The centralized automation-framework lessons belong in the top-level `基准化经验库.md`, not in this protocol package.

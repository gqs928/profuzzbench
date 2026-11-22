# Protocol baseline #110: modbus-tk Modbus/TCP 1.1.5

This package benchmarks the Modbus/TCP server path using the upstream [`modbus-tk` 1.1.5 PyPI release](https://pypi.org/project/modbus-tk/1.1.5/) source distribution. The sdist SHA-256 is `77a72a3ad9d5d32a1d2110bc04216680ca57d7522912e0f271e9bf5f1b701b36`; the target uses the library's `TcpServer` API through the included harness.

The profile uses AFLNet with a custom MBAP request/response-state parser. It submits deterministic binary ADUs on loopback port 1503 inside a container launched with `--network none`. Each testcase restarts the target server. This is black-box protocol-state feedback; Python source coverage is not claimed.

The 14 seeds cover FC01/02/03/04/05/06/0F/10/16/17, a pipelined sequence, an unsupported function, an invalid MBAP length and a truncated ADU. Complete-frame seeds are validated against MBAP Protocol ID and Length; malformed inputs are kept as explicitly labelled negative cases. All seed hashes are recorded in the run evidence.

Build and run from `profile/modbus-benchmark/`:

```sh
docker build -t codex-benchmark-modbus:2026-11-18-r1 .
mkdir -p "$PWD/results/110-modbus-tk"
docker run --rm --network none --user "$(id -u):$(id -g)" -v "$PWD/results/110-modbus-tk:/results" codex-benchmark-modbus:2026-11-18-r1 /opt/modbus/run.sh /results/formal 1800 modbus-tk
```

Passing the invoking host UID/GID lets the benchmark write the mounted evidence directory without relaxing its permissions. At runtime, deterministic seeds are regenerated under `results/seed-source/` and compared to the image-bundled manifest; installed profile files stay read-only.

The acceptance checklist, measured duration, reset timings, queue replay, smoke checks, listener shutdown and cleanup record are included in this package. Framework guidance is maintained centrally in `基准化经验库.md`; no experience entry is bundled here.

The first preflight attempt failed before target startup because it tried to rewrite `/opt/modbus/seeds` as the host-mapped UID. The profile now writes seeds only beneath the results mount and verifies that their hashes match the bundled corpus. The corrected 60-second preflight passed; both attempts are retained in `evidence/preflight-v0/` and `evidence/preflight-r1/`.

## Formal result

The AFLNet mutation timer measured 1,800.003 seconds. The run completed with 865 executions, 14 response-state paths, 5 cycles, 100.00% reported stability, and zero unique crashes or hangs. The 0.00% AFLNet bitmap is not source coverage. All 895 testcase resets succeeded (median 1,133 ms, p95 1,155 ms, maximum 1,184 ms). The 14 initial seeds and 14 final queue entries replayed with zero infrastructure failures or target exits: 13 produced a response and 1 was silent, while all 28 target processes remained alive. FC03, FC06 and illegal-function smoke checks passed before and after the campaign, and the listener closed on cleanup. The relatively high reset cost constrains throughput and is part of this baseline.

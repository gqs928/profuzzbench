# Protocol baseline #109: libmodbus Modbus/TCP 3.2.0

This package benchmarks the Modbus/TCP server path from the upstream libmodbus 3.2.0 release. The target is an included single-client server harness statically linked to upstream libmodbus; the library and harness are built with AddressSanitizer and UndefinedBehaviorSanitizer. The [official release](https://github.com/stephane/libmodbus/releases) is tag `v3.2.0`, commit `a9b025d12289855490b10d77461c99e001abfc0f`.

The profile uses AFLNet with a custom MBAP request/response-state parser. It submits deterministic binary ADUs on loopback port 1502 inside a container launched with `--network none`. Each testcase restarts the target server. The profile reports black-box response-state feedback and sanitizer results; it does not claim line coverage for libmodbus.

The 14 seeds cover FC01/02/03/04/05/06/0F/10/16/17, a pipelined sequence, an unsupported function, an invalid MBAP length and a truncated ADU. Complete-frame seeds are validated against MBAP Protocol ID and Length; malformed inputs are kept as explicitly labelled negative cases. All seed hashes are recorded in the run evidence.

Build and run from `profile/modbus-benchmark/`:

```sh
docker build -t codex-benchmark-modbus:2026-11-18-r1 .
mkdir -p "$PWD/results/109-libmodbus"
docker run --rm --network none --user "$(id -u):$(id -g)" -v "$PWD/results/109-libmodbus:/results" codex-benchmark-modbus:2026-11-18-r1 /opt/modbus/run.sh /results/formal 1800 libmodbus
```

Passing the invoking host UID/GID lets the benchmark write the mounted evidence directory without relaxing its permissions.

The acceptance checklist, measured duration, reset timings, queue replay, smoke checks, listener shutdown and cleanup record are included in this package. Framework guidance is maintained centrally in `基准化经验库.md`; no experience entry is bundled here.

## Formal result

The AFLNet mutation timer measured 1,800.168 seconds. The run completed with 3,376 executions, 14 response-state paths, 5 cycles, 100.00% reported stability, and zero unique crashes or hangs. The 0.00% AFLNet bitmap is not source coverage. All 3,406 testcase resets succeeded (median 37 ms, p95 50 ms, maximum 327 ms). The 14 initial seeds and 14 final queue entries replayed with zero infrastructure failures or sanitizer findings: 11 produced a response and 3 were silent, while all 28 target processes remained alive. FC03, FC06 and illegal-function smoke checks passed before and after the campaign, and the listener closed on cleanup.

The initial formal run is tied to the image ID in `evidence/build/image-id.txt`. The later reproducibility image `codex-benchmark-modbus:2026-11-18-r1` changes seed-generation output to the writable results mount; target and AFLNet binaries are unchanged, and the generated 14-seed manifest matches the bundled lock byte for byte. The r1 preflight measured 60.085 seconds, 150 executions and 14 paths; seed and queue replay passed 14/14 with the same 11-response/3-no-response classification. The first preflight attempt had stopped before target startup on a bind-mount UID permission error; that setup failure and the corrected run are retained under `evidence/`.

# PyModbus 3.16.2 — acceptance record

Status: completed. The scoped baseline passed and its formal evidence is included in this package.

- Source: upstream v3.16.2, commit `21842b1eb2d3d2790d55bfbb8862b1003697488a`; source archive hash and build identity are recorded.
- Seeds: 14 deterministic MBAP/Modbus requests and parser-negative cases; source checks passed.
- Formal: 1,800.042 measured mutation seconds, 1,842.106 seconds total wall time, AFLNet exit 0; 1,595 executions, 14 response-state paths, 10 cycles, 100% reported stability, 0 crash candidates and 0 hang candidates. `bitmap_cvg=0%` is an AFLNet helper metric, not source coverage.
- Replay: all 14 initial seeds and all 14 final queue entries replayed; each set had 12 responses and 2 expected no-responses, with no infrastructure failures, sanitizer findings, or target exits.
- Smoke and cleanup: FC03, FC06, FC01 and unsupported-function smoke passed before and after; 1,625/1,625 resets succeeded; listener closed; exact task image and unreferenced build cache were removed (see `CLEANUP.txt`).

The profile covers the PyModbus Modbus/TCP server path. It does not claim target source coverage.

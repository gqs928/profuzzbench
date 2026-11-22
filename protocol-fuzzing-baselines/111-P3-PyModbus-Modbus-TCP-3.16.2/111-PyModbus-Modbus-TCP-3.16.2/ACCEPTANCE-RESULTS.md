# Acceptance results — PyModbus 3.16.2

**Result: passed** for the scoped PyModbus Modbus/TCP server profile.

- Source identity: upstream `v3.16.2`, commit `21842b1eb2d3d2790d55bfbb8862b1003697488a`; source archive SHA-256 is checked in `source/SHA256SUMS`.
- Target identity: runtime import reported PyModbus `3.16.2`; image was based on the pinned Ubuntu 24.04 digest and ran with Docker `--network none`.
- Smoke: pre-run and post-run FC03, FC06, FC01 and unsupported-function exception responses matched the expected bytes.
- Seeds: all 14 deterministic seed hashes passed. Initial and final queue replays each accounted for 14/14 inputs with zero infrastructure failures, target exits or sanitizer findings. Each had 12 responses and two no-response inputs: the deliberately invalid-length and truncated ADUs; all target processes remained alive.
- Formal campaign: AFLNet's mutation timer recorded **1,800.042 seconds** against the `AFLNET_MUTATION_START` marker and exited 0. It completed 1,595 executions, 14 response-state paths, 10 cycles, 100% reported stability, 0 crash candidates and 0 hang candidates. `bitmap_cvg=0.00%` is AFLNet feedback and is not source coverage; the target was not instrumented.
- Reset and cleanup: 1,625/1,625 reset-hook events succeeded (median 103 ms, p95 118 ms, maximum 215 ms). The post-run listener check confirmed port 1502 closed.
- The task-specific Docker image and its unreferenced build cache were removed after the package was staged; `CLEANUP.txt` records the exact image ID and reclaimed space.

Scope is limited to Modbus/TCP. This result does not cover Modbus RTU, serial transports, or other PyModbus APIs.

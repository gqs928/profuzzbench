
## TCP direct-drive update (2026-12-06)

A persistent loopback TCP harness now passes each fuzzed TACACS+ frame through the target's `read_packet()` socket read path. The 5-second short run passed with 565,180 TCP frames. The 1,800-second formal run passed with 305,439,687 TCP frames, 2,734,068 accepted packets, `cov=212` / `ft=1230`, 204 new units, and final replay exit 0; no sanitizer report was recorded. This exercises the target packet reader over TCP, not the full daemon listener or authentication policy. See `TCP-DIRECT-DRIVE-ACCEPTANCE-2026-12-06.md`.

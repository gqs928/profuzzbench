# Unified-entry short check — 2026-12-09

Status: PASS for direct IKEv2 SA_INIT datagram drive; same-path 30-minute formal run reused.

- Entry: `./run.sh results/entry-check-5s-20261209 5 81`.
- Libreswan 5.4.1 Pluto received mutated IKE_SA_INIT datagrams over UDP/500 in the isolated loopback topology. This is parser/process-health stress; it does not establish a completed IKE negotiation.
- Five-second request completed in 6 seconds: 4 iterations, 4 UDP/500 listener-ready checks, 4 post-input Pluto survival checks, 0 crashes, 1,536 packet bytes.
- Independently checked 4/4 packet JSON sidecars against packet SHA-256, source-seed SHA-256, IKE header template, and encoded packet length.
- Reuses the existing accepted 1,800-second campaign on this same Pluto UDP/500 path: 1,367/1,367 readiness/survival checks, 0 crashes. No formal campaign was repeated.
- Build uses the pinned 5.4.1 source archive and the recorded official Ubuntu mirror; exact container package versions and image ID are archived in `build-evidence/current-entry-2026-12-09/`.

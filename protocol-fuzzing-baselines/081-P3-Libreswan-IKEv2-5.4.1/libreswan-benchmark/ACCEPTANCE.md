# Acceptance — Libreswan 5.4.1 IKEv2/UDP benchmark

## Scope and input basis

This profile adapts the packet-header template from Libreswan's upstream testing/pluto/fuzzer-ikev2-01 scanner. It drives the Pluto daemon over UDP/500 inside an isolated container. Each iteration starts Pluto, confirms a UDP/500 listener, loads the upstream test connection, sends exactly one IKE_SA_INIT datagram, checks process survival, and stops Pluto.

The three seed packets preserve the upstream 28-byte SA_INIT header template and have intentionally malformed/random payload bodies; they are parser probes, not valid IKE handshakes. Mutations affect the body only and recompute the IKE packet length. Each datagram has a JSON sidecar with campaign seed, iteration, source seed/hash, mutation operations, packet hash, header fields, and length. The campaign has no instrumentation or coverage feedback.

## Build and run

- Official source archive: Libreswan 5.4.1; SHA-256 is recorded in source/PROVENANCE.txt.
- Build: Ubuntu 24.04, GCC, GNU Make (-j2); the profile sets upstream INITSYSTEM= so Pluto starts/stops directly without a systemd service manager in the container.
- Final image: sha256:a72bf10464b432c0f06bb61663f428eb9d5d4289025540c581540ff5f2a502a; exact package list and rootfs layers are recorded under results/build-evidence/.
- Container: one CPU, 2 GiB memory, no network, NET_ADMIN and NET_RAW only for the container's loopback IKE test topology.
- Formal run: 1,800 seconds, deterministic campaign seed 20261115, one packet per Pluto start/stop cycle.

## Result

The formal run exited 0 after exactly 1,800 seconds: 1,367 packets (579,152 bytes), 1,367/1,367 UDP/500 readiness checks, 1,367/1,367 post-input process-survival checks, and 0 process crashes. Every saved packet and JSON sidecar was checked: all packet SHA-256 values, source-seed SHA-256 values, preserved header templates, and recomputed lengths match. The 60-second preflight exited 0 with 45/45 readiness and survival checks and 0 crashes. See results/formal-30m/metrics.json, raw logs, packet files, and sidecars.

## Limits and build diagnostics

This is a deterministic UDP parser stress profile, not a coverage-guided fuzzer. It reports packet count/bytes and target health only; coverage, AFLNet stability/bitmap, and a fuzzer-generated queue are not applicable. The run log contains a repeated, nonfatal warning because the upstream config file's /tmp/pluto.log overrides the wrapper's default logfile path.

Two earlier image-build attempts are retained under results/diagnostics/: the first compiled the source but failed to install a systemd unit because the container had no unit-directory setting; the second had an incomplete apt index after default Docker networking could not consistently reach the Ubuntu mirror. The final image builds successfully with INITSYSTEM= and Docker host networking. Ubuntu APT package versions were not pinned to a dated snapshot; the exact final image ID, package inventory, and rootfs layers are recorded.

## Follow-up cleanup (2026-11-15)

A later Docker inventory found one exited Libreswan 5.4.1 build container (exit 2) referencing an untagged 545,617,758-byte intermediate image. The pre-removal container and image inspections are preserved under `results/build-evidence/followup-cleanup-2026-11-15/`. The exact container and image were removed; Docker also deleted their now-unreferenced untagged parent layers. Verification confirms both target IDs are absent and the tagged `ubuntu:24.04` base image remains. No global prune was run. The package and SHA-256 sidecar were refreshed after adding this evidence.


## Unified entry check — 2026-12-09

The new `run.sh OUTDIR DURATION_SECONDS SEED` entry passed a five-second direct-drive check (completed in six seconds): 4/4 UDP/500 listener readiness checks, 4/4 post-datagram Pluto survival checks, 0 process crashes, 1,536 bytes sent. All four packet sidecars were independently checked against packet/source-seed hashes, preserved header templates, and encoded packet lengths. The accepted same-path 1,800-second formal result is reused; no formal run was repeated. Scope remains IKE_SA_INIT datagram/parser stress and process health, not a completed IKE negotiation.

The current wrapper build kept the official Libreswan 5.4.1 source. The optional Ubuntu mirror setting was added to the Dockerfile/build script because Docker Hub and the canonical APT route were unavailable or too slow. The final build used the JAIST Ubuntu mirror; APT checks remained enabled. Exact package inventory and image ID are archived under `build-evidence/current-entry-2026-12-09/`. The short-check image was removed after the run.

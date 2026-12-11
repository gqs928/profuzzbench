# tac_plus-ng TACACS+ request-body validator baseline

This benchmark pins the official `master` snapshot recorded in [UPSTREAM.txt](UPSTREAM.txt). Upstream is continuously updated and does not publish a stable release number, so the full commit SHA is the reproducible version identifier.

The fuzzer compiles the exact static request-body length validators from `upstream/tac_plus-ng/packet.c`: `authen_pak_looks_bogus()`, `author_pak_looks_bogus()`, and `accounting_pak_looks_bogus()`. The harness builds a `tac_pak` buffer with the same `sizeof(tac_pak) + datalength` allocation expression used by `tac_read()`, then passes its post-decryption plaintext packet representation to those upstream functions. A custom mutator repairs only the outer fixed header's version, type and declared payload length so mutations continue to reach these body checks and can shrink to short payloads.

Coverage is limited to AUTHEN START/CONT, AUTHOR and ACCT body-length validation. It does not exercise the daemon event loop, TCP/TLS framing, packet decryption, session state, configuration parsing, authentication backends, or command policy. Findings therefore apply to the selected upstream body-validation routines and need confirmation against a running server before being described as an end-to-end daemon issue.

## Seeds

`seeds/corpus/` contains synthetic well-sized request bodies and fixed-header-present malformed length cases. `seeds/malformed-boundaries/` holds small body-size triage probes separately, because they are intended to probe whether the upstream validators read their fixed fields before checking the payload length. Every fixture is generated deterministically by `seeds/generate_seeds.py`; [SEED-MANIFEST.tsv](seeds/SEED-MANIFEST.tsv) records expected classification, length, SHA-256 and construction basis. No traffic captures or credentials are used.

The layouts follow [RFC 8907](https://www.rfc-editor.org/rfc/rfc8907.html) and the pinned implementation's `upstream/tac_plus-ng/protocol_tacacs.h` definitions. Seed bytes are plaintext at the validator boundary; the harness does not simulate the earlier wire-encryption layer.

## Running

Build the pinned image from this directory with `docker build -f Dockerfile -t tac-plus-ng-benchmark:master-843586f .`. `run-host-campaign.sh` starts one CPU-limited, network-isolated target for the requested duration and stores the corpus, sanitizer artifacts, logs and toolchain metadata under `results/`. The campaign uses libFuzzer fork mode with crash continuation so a sanitizer finding does not prevent the requested time budget from being collected; any finding must still be triaged and replayed independently.

The protocol experience for the automatic framework belongs in the central [基准化经验库](../基准化经验库.md), not in this per-protocol delivery directory.

## TCP direct-drive update (2026-12-06)

A persistent loopback TCP harness now transports each TACACS+ input to the same instrumented packet validators used by the fuzz profile. The 6-second short check passed with 140 TCP frames. The 1,800-second direct campaign passed with 40,374 TCP frames, 870 accepted packets, `cov=43` / `ft=72`, 94 new units, and successful 59-file replay; no sanitizer finding was recorded. This covers packet validators reached over TCP, not the complete daemon listener or authentication flow. See `TCP-DIRECT-DRIVE-ACCEPTANCE-2026-12-06.md`.

# Acceptance — Mbed TLS 4.2.0 TLS parser

## Scope

The benchmark uses the upstream `programs/fuzz/fuzz_server.c` libFuzzer target. Each TLS peer input enters the production Mbed TLS server implementation through its fuzz BIO, `mbedtls_ssl_handshake`, and (after a successful handshake) `mbedtls_ssl_read`. It does not start a TCP listener or perform an external client/server handshake. The upstream `programs/fuzz/corpuses/server` seed is preserved byte-for-byte.

## Build and run

- Source: official Mbed TLS 4.2.0 release archive; SHA-256 is recorded in `source/PROVENANCE.txt`.
- Target: `/opt/mbedtls/fuzz_server`, built with Clang 17, libFuzzer, and AddressSanitizer.
- Configuration: `MBEDTLS_PLATFORM_TIME_ALT` enabled, following upstream fuzz-target guidance.
- Formal run: 1 CPU, requested 1,800 seconds; engine reported 1,801 seconds; maximum input 1,048,575 bytes; 1-second per-input timeout; 2,048 MiB RSS limit.
- RNG seed: `337783285`, extracted from the original startup log.
- Image: `sha256:f97a278eb7eca951f8569792f0e8aa58cf8ec2683b7f37edc3908bfa7635193b`.

## Result

The formal run exited 0 after 3,692,856 executions at 2,050 executions/second. The last progress record reported `cov=1984`, `ft=4004`; libFuzzer final statistics reported 1,587 new units and 680 MiB peak RSS. The saved final corpus contains 569 files (239,282 bytes). No crash artifact or ASan/UBSan report was found.

The 60-second preflight and 1,801-second formal campaign use the same upstream server-role fuzzer path. Source review confirms the input is consumed by the production TLS server handshake/read APIs through the fuzz BIO, which satisfies direct protocol-parser/state-machine input scope without claiming TCP transport coverage.

A separate libFuzzer merge/replay pass processed all 569 saved corpus files against the same image and exited 0 without sanitizer reports. See `results/replay-validation/replay.json` and `replay.log`. The merge-run counters describe that separate pass and should not be compared directly with the formal-run cov/ft.

## Limitations and warnings

The log includes an LLVM symbolizer warning (`invalid path to external symbolizer`, followed by fallback). This did not cause a nonzero exit, sanitizer report, or artifact, but symbolized stack traces would be less useful if a future crash occurs. The Docker build record documents the exact final image and rootfs layers; Ubuntu APT dependencies were not frozen to a dated package snapshot, so the Dockerfile is not a fully time-independent OS package lock.

AFL++ attempts are kept under `results/diagnostics/` as diagnostics only and are excluded from the formal metrics. The formal backend is the upstream in-process libFuzzer target.

## Follow-up cleanup (2026-11-15)

A later Docker inventory found two untagged BuildKit image results, each about 1.2 GB. Their image configuration and history identify the Mbed TLS 4.2.0 `fuzz_server` target and source archive; neither image had a container reference. The full pre-removal inspect/history and exact removal output are preserved under `results/build-evidence/followup-cleanup-2026-11-15/`. Both exact image IDs are now absent, while the `ubuntu:24.04` base image remains. No global prune was run. The package and SHA-256 sidecar were refreshed after adding this evidence.

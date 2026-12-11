# strongSwan 6.1.0 IKEv2 parser benchmark acceptance

## Target and reproducibility

- Implementation: strongSwan 6.1.0; official source archive SHA-256 `fe6c97481298767213cfc2e9a1da29fdd8018d481ff4cb9cf0283099654f20d4`.
- Harness: upstream `fuzz/fuzz_ike.c` from the exact 6.1.0 tag, supplied separately because the official release archive omits it; SHA-256 `3853f3fc5f1dac8498a2b6a8d47edc8faa8dee6ed344011876d2cad679c27b0e`.
- Target: upstream `fuzz/fuzz_ike.c`; each input is passed as IKEv2 packet bytes to strongSwan's `packet_create_from_data`, `message_create_from_packet`, then production `parse_header` and `parse_body`. No daemon or network listener is started.
- Build: Clang 17, libFuzzer, AddressSanitizer; image ID `sha256:c66eee62979779019082be87f8f12ba4cac420b0d04c08dc1c12dd7796eb364f`.
- Runtime limits: one CPU, 3 GiB container memory, no network; `-max_total_time=1800`, `-max_len=10000`, `-timeout=1`, `-rss_limit_mb=2048`.
- Initial corpus: exactly four `.bin` IKEv2 header/SA_INIT inputs, all SHA-256 verified. The runner copies only `*.bin`; README and checksum metadata are not fuzz inputs.

## Results

The 60-second preflight completed in 61 seconds with exit code 0: 3,925,340 executions, 64,349 executions/second, 2,839 new units and 594 MiB peak RSS.

The formal libFuzzer round completed in 1,801 seconds with exit code 0: 83,372,078 executions, 46,292 executions/second, 6,256 new units and 825 MiB peak RSS. The final corpus contains 1,051 files; no crash artifact was produced. Final corpus merge/replay processed all 1,051 inputs and exited 0, retaining 848 inputs with 3,239 features and 810 coverage edges.

The 61-second preflight, 1,801-second formal run, and final corpus replay use this same IKE parser path. The short and formal evidence therefore apply to direct protocol-packet input at the parser/component scope; they do not establish IKE daemon listener or full SA negotiation coverage.

`cov`/`ft` and merge coverage edges are libFuzzer instrumentation counters, not source line/function percentages. AFLNet stability, service readiness and network replay do not apply to this in-process parser target.

## Diagnostics and limitations

The formal log contains an ASan `printf` interceptor warning for `%N` and a warning that the configured external symbolizer path is unavailable. No ASan error, sanitizer summary, crash artifact or nonzero exit was observed. ASan instrumentation was active, but a future crash stack could lack symbol names. The Dockerfile installs Clang/LLVM packages without a dated APT snapshot; the exact image ID and installed package inventory are retained under `results/build-evidence/`.

One earlier 542-second attempt is retained under `results/diagnostics/formal-30m-attempt-01-invalid-seedset/` but is explicitly excluded from these metrics: the then-current runner also copied README/checksum metadata into the fuzzer corpus. The accepted run uses the corrected runner and begins with four files, as recorded in its log. An earlier preflight with the same seed-copy mistake is separately marked as invalid in diagnostics.

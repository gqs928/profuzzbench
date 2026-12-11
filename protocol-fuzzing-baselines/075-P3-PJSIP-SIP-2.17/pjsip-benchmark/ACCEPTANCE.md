# Acceptance record

Status: complete.

- Implementation: PJSIP/pjproject 2.17, tag commit `5a457451fa2712ba18e12b01738e8ff3af2b26fd`.
- Target: upstream `tests/fuzz/fuzz-sip.c` using `LLVMFuzzerTestOneInput`.
- Scope: SIP message parsing and the target's selected header/body, transaction, authentication, and dialog paths; in-process only, no listening SIP service.
- Fuzz engine: LLVM libFuzzer with AddressSanitizer, one worker; source seed corpus is the upstream `fuzz-sip_seed_corpus.zip`.
- Preflight: 60 seconds; 661,112 executions, 6,816 new units, 1,436 covered edges, 5,002 features, 456 MB peak RSS, exit code 0, no sanitizer/crash markers. The first attempt completed its fuzz run but the reporting wrapper failed because Python 3 was missing; Python 3 was added and the complete preflight was repeated successfully.
- Formal: `pjsip-fuzz-30m-20261113`, requested 1,800 seconds; libFuzzer completed 1,865 seconds (1,872-second outer wall-clock span), 7,840,988 executions, 24,710 new units, 1,519 covered edges, 6,843 features, 532 MB peak RSS, exit code 0, no sanitizer/crash markers.
- Final-image smoke: 10 seconds; 115,149 executions, 2,436 new units, 1,385 covered edges, 4,234 features, 418 MB peak RSS, exit code 0, no sanitizer/crash markers.

Report libFuzzer native time, execution, edge/feature, and corpus-growth metrics. AFLNet stability/bitmap, service readiness/listener, and network replay evidence do not apply. Final acceptance requires a successful 30-minute run without sanitizer/crash markers, saved logs/metrics/corpus, standalone ZIP CRC/SHA-256 validation, and exact image cleanup after confirming no container references. Framework guidance belongs only in the central aggregated experience library.

## Direct UDP SIP entry — 2026-12-09

Status: complete for loopback UDP receipt, PJSIP SIP parsing, and response generation. This is a separate target path from the original in-process parser campaign above.

- Entry: `./build.sh` then `./run.sh OUTDIR DURATION_SECONDS SEED`; the direct entry uses an instrumented PJSIP 2.17 UDP transport bound to loopback and sends fuzz inputs as actual UDP datagrams. PJSIP parses accepted requests and generates SIP responses. The native build and run path were used for this acceptance.
- Short check: requested 5 seconds, 6 engine seconds, 315 executions, 85 new corpus units, `cov=1383`, `ft=2776`, 66 MiB peak RSS, exit 0. It sent 314 datagrams, delivered 31 parseable SIP requests, generated 31 responses, and received 10 replies. No crash, timeout artifact, ASan, or UBSan diagnostic.
- Formal: requested 1,800 seconds, 1,801 engine seconds, 82,328 executions, 1,879 new corpus units, `cov=1594`, `ft=4235`, 435 MiB peak RSS, exit 0. It sent 82,159 datagrams, delivered 959 parseable SIP requests, generated 959 responses, and received 347 replies. No crash, timeout artifact, ASan, or UBSan diagnostic.
- Fresh-process replay: all 662 saved corpus files were loaded; 667 executions completed in 13 seconds, `cov=1594`, `ft=4232`, exit 0; 665 datagrams were sent, 37 requests parsed and answered, and 13 replies received. No crash or sanitizer diagnostic.
- The accepted prior in-process formal remains separately recorded above (1,865 seconds, 7,840,988 executions). It is not used as evidence for UDP transport activity.
- Scope: direct UDP receipt, SIP message parsing, and response generation. No completed registration, call, or authentication exchange is claimed.

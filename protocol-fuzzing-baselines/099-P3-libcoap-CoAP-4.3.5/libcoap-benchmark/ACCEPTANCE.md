# #99 libcoap CoAP 4.3.5 acceptance

## Scope and version

The profile uses the official libcoap 4.3.5 stable release. It fuzzes the offline `coap_pdu_parse(COAP_PROTO_UDP, ...)` PDU parser with LLVM libFuzzer, AddressSanitizer, and UndefinedBehaviorSanitizer. The target library itself is built with `-fsanitize=fuzzer-no-link,address,undefined`; the harness is linked with libFuzzer. Coverage therefore measures this parser path, not a live CoAP server, network transport, DTLS, or session behavior. Upstream version references: [libcoap official site](https://www.libcoap.net/) and [versioned documentation](https://libcoap.net/documentation.html).

## Formal run

- Container: `libcoap-99-formal-instrumented`; image: `libcoap-benchmark:4.3.5` (image ID recorded in the build/cleanup evidence).
- Isolation: Docker network `none`, 1 CPU, 3 GiB memory limit, no swap beyond the limit.
- libFuzzer elapsed time: 1,801 seconds; outer monotonic interval: 1,801.169 seconds.
- Exit status: fuzzer 0; corpus replay 0; artifact replay 0.
- Fuzzer totals: 15,530,863 executions, 8,623 average executions/second, 4,954 new units, `cov=546`, `ft=2122`, 667 final corpus files, 506 MiB peak RSS.
- Replay: 8/8 canonical seeds passed; 686 corpus samples replayed with zero failures; no crash artifacts.

`cov`/`ft` are libFuzzer instrumented feature counters; they are not source-line coverage. The final campaign log is retained as a 2 MiB tail with live progress and a separate exact final-metrics capture. The target emitted very high-rate parser warnings, so the log was bounded during the run to protect disk space; this did not alter the corpus or campaign process.

The package includes the canonical seeds and checksums, exact target executable and instrumented shared library, locked source/build evidence, formal run records, and replay results. Automation-framework experience is maintained only in the central experience library.

## Docker cleanup

The formal, preflight, and failed diagnostic libcoap containers and their target-specific images were removed only after the initial ZIP CRC/SHA check. Exact IDs and post-cleanup verification are recorded in `results-user/libcoap-99-formal/image-cleanup.txt`; no global prune was used. The ZIP and SHA-256 sidecar were regenerated after adding this cleanup evidence.

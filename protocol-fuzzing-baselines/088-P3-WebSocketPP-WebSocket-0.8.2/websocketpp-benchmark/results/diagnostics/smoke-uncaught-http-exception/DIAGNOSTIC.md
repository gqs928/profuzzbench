# Excluded initial smoke: uncaught malformed HTTP exception

The first 1,000-run build smoke began with exactly 12 manifest-listed seeds in the isolated `build/smoke-corpus/`; the canonical `seeds/` directory remained unchanged. At run 14, libFuzzer mutated a valid Upgrade header into an invalid header name and `request.consume()` threw the documented `websocketpp::http::exception` (`Invalid header name`), which escaped the harness and terminated the process. This exposed a harness adaptation defect, not a confirmed memory-safety issue in the parser.

Preserved evidence: the original fuzzer log, exact crash input, pre-fix harness reconstruction, and binary used in that run. The source-visible correction catches only `websocketpp::http::exception` around HTTP request parsing; sanitizer findings and unrelated exceptions remain visible. This attempt is diagnostic only and is excluded from all formal metrics. The corrected build smoke is run in a separate corpus and artifact directory.

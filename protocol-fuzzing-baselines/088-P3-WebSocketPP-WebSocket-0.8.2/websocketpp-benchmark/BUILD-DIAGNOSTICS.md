# Build and harness diagnostics

The first 1,000-run smoke began with the 12 expected seed files in an isolated temporary corpus. At run 14, mutation changed an HTTP header name and the upstream HTTP request parser threw its documented `websocketpp::http::exception` (`Invalid header name`). The exception escaped the first harness and caused a process termination. This is a harness error-path gap; no sanitizer memory-safety finding was reported.

The original log, input, pre-fix harness reconstruction, and binary are preserved under `results/diagnostics/smoke-uncaught-http-exception/`. The harness now catches only `websocketpp::http::exception` around `request.consume()`. Invalid syntax is treated as a normal rejection; ASan findings and unrelated exceptions still fail the run. The corrected 1,000-run smoke passes.

The initial smoke's libFuzzer mutations were confined to `build/smoke-corpus/`; the canonical seed folder remained exactly 12 files, with all manifest hashes verified before and after. The formal runner repeats this exact-set check and stages only manifest-listed files.

Ubuntu APT packages are recorded in `build/build-lock.txt` and the formal result, but APT repositories are not snapshot-pinned. The image and package records identify the environment used; they do not promise a bit-for-bit rebuild from a future package index.

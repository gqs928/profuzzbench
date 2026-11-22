# WebSocket++ 0.8.2 benchmark acceptance

## Target and scope

The profile pins the official WebSocket++ 0.8.2 source archive (SHA-256 in `source-lock.json`) and drives the upstream `websocketpp::processor::hybi13` server processor and HTTP request parser in-process. It parses an HTTP/1.1 Upgrade request, validates the WebSocket handshake, initializes the upstream handshake response state, and incrementally consumes any following client frames. It does not open a socket, run the network transport, negotiate extensions, enable TLS, or execute application callbacks. `cov`/`ft` are libFuzzer feedback counters/features, not source-line coverage.

The initial corpus has 12 deterministic handshake-plus-frame inputs. Valid frame cases follow the upstream `test/processors/hybi13.cpp` parser-test pattern and RFC 6455 structure, including masked text/binary and control frames, fragmentation, and length boundaries. Additional cases cover invalid HTTP method/version, missing key, reserved opcode, unmasked frames, and truncated lengths. The manifest records bytes, SHA-256, and case rationale. Initial canonical corpus and the formal campaign both used exactly 12 manifest-verified files.

## Accepted campaign

The corrected 60-second preflight found exactly 12 files and completed 2,089,389 runs in 61 seconds, with exit 0, 6,505 new units, 34,252 average executions/second, and 565 MiB peak RSS.

The formal libFuzzer/ASan campaign completed 1,801 seconds with exit 0: 33,213,955 executions, 15,612 new units, 18,441 average executions/second, `cov=784`, `ft=3498`, and 574 MiB peak RSS. The final progress line and structured stats are retained in this directory. No ASan report or crash artifact was produced.

Independent libFuzzer merge/replay processed all 893 final campaign corpus files with exit 0 and retained 625, with 784 coverage edges and 3,498 features. A separate 1,000-run post-smoke completed with exit 0. SHA-256 inventories before and after validation match, confirming that merge and smoke left the formal corpus unchanged.

## Excluded initial smoke and correction

The first build smoke mutated only a copied corpus, then reached an invalid HTTP header at run 14. The upstream HTTP parser documentedly threw `websocketpp::http::exception` (`Invalid header name`); the initial harness let that expected input-rejection exception escape. Its exact input, log, binary and pre-fix harness reconstruction are preserved under `results/diagnostics/smoke-uncaught-http-exception/` and excluded from campaign results. The harness now catches only that exception around `request.consume()`. Sanitizer findings and unrelated exceptions remain visible. The corrected 1,000-run smoke passed; canonical seed hashes were verified before and after.

One external-symbolizer path warning appeared in the formal log. The image has no `llvm-symbolizer`; this affects future stack symbolization only. The warning is recorded separately and is not an ASan finding.

## Build and cleanup boundary

The image was `websocketpp-benchmark:0.8.2`, exact ID and rootfs layers in `results/formal-30m/container-image-inspect.txt`; all installed package versions are in `container-packages.tsv`. Ubuntu APT was not snapshot-pinned, so these records identify the tested image but do not guarantee rebuilding identical APT packages from a future index.

The package contains the source archive, harness and seed generator/manifest, exact tested harness binary, build and smoke evidence, preflight, full formal corpus/log, merge and post-smoke evidence, and excluded diagnostic attempt. Framework experience is recorded only in the central `基准化经验库.md`.

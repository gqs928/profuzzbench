# H2O HTTP direct-drive acceptance

## Source and build

- Official repository commit: `d3e43fcf00c3e6b17826b95d2d362d646185918a`; source archive SHA-256: `23706494c2ad840ff4786c4d18fd8438e369399afc98e5f6038c42cca71cf838`.
- Compiler: Clang/Clang++ 21.1.8; CMake 4.4.5; LLVM libFuzzer 21 and AddressSanitizer. `ASAN_OPTIONS=detect_leaks=0` was used; AddressSanitizer checks remained enabled.
- Targets: upstream `source/fuzz/driver.cc` compiled as HTTP/1 and HTTP/2, plus upstream `source/fuzz/driver_url.cc` for URL parsing.

## Direct-drive path and limits

For HTTP/1 and HTTP/2, each fuzz input is written by a client thread over a connected `AF_UNIX/SOCK_STREAM` socket pair. The peer endpoint is handed to H2O as an accepted connection; `h2o_http1_accept` or `h2o_http2_accept` processes the request on H2O's event loop. The harness reads server output and supports a local mock upstream for proxy requests. Thus the HTTP campaigns drive H2O's service-side request handling over a real connected stream and exercise parser, dispatch, and response paths. This is the upstream fuzz seam; it does not start an external IP listener or test TCP accept/listen lifecycle.

The URL target passes each fuzz input directly to H2O's `h2o_url_parse`; it is a component parser target, not a network service campaign.

## Short direct-path checks

The direct-drive check replayed the package's upstream seed corpora and requested 100 additional libFuzzer runs per target. Logs and exit codes are under `results/direct-drive-short-20261207/`.

- HTTP/1: 1,972 input corpus files; 3,147 total executions in 121 seconds; `cov=2583`, `ft=11649`, 256 MiB peak RSS; exit 0. Malformed requests produced upstream `proxy.c` I/O diagnostics. No AddressSanitizer report appeared.
- HTTP/2: 1,272 corpus files; 1,919 total executions in 64 seconds; `cov=1540`, `ft=6383`, 157 MiB peak RSS; exit 0.
- URL: 90 corpus files; 100 executions; `cov=52`, `ft=75`, 47 MiB peak RSS; exit 0.

## Reused formal campaigns and replay

No new 30-minute campaign was needed: the existing formal runs use the same upstream targets and the same HTTP/1 or HTTP/2 accepted-connection path. The preserved campaign records under `results/http1/formal/`, `results/http2/formal/`, and `results/url/formal/` report:

- HTTP/1: 1,801 seconds, 49,060 executions, `cov=2558` / `ft=11722`, 286 MiB peak RSS. Replay processed 2,198 files across official, preflight, and formal corpora; the merge retained 1,864 entries. The 100-run post-campaign smoke also completed. Expected proxy I/O diagnostics from malformed inputs were recorded; no sanitizer finding or crash artifact was reported.
- HTTP/2: 1,801 seconds, 60,309 executions, `cov=1495` / `ft=6266`, 257 MiB peak RSS. Replay processed 1,413 files and the merge retained 1,057 entries. The post-campaign smoke completed; no sanitizer finding or crash artifact was reported.
- URL: 1,801 seconds, 1,910,946,837 executions, `cov=53` / `ft=77`, 511 MiB peak RSS. Replay processed 101 files; the merge retained 37 entries. The post-campaign smoke completed; no sanitizer finding or crash artifact was reported.

Formal parameters and raw run/replay logs are preserved in each target's `results/` directory. The short direct-path checks above verify the current seed corpora and binary entry points; the previously completed formal campaigns remain the formal evidence for those same paths.


## Common entry refresh — 2026-12-10

`./run.sh OUTDIR DURATION_SECONDS SEED` with `2 135` executed all three packaged profiles and exited 0. Existing corpora are replayed before the timed phase, which dominated elapsed time: HTTP/1 processed 3,072 executions in 121 seconds (`cov=2590`, `ft=11660`, 257 MiB RSS); HTTP/2 processed 1,820 in 65 seconds (`cov=1528`, `ft=6370`, 156 MiB RSS); URL parsing processed 2,863,539 in 3 seconds (`cov=53`, `ft=79`, 393 MiB RSS). The malformed HTTP/1 corpus produced the already documented proxy I/O diagnostic; no sanitizer report appeared. The numeric seed is passed to libFuzzer. Existing same-driver 1,801-second formal campaigns remain applicable.

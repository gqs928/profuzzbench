# H2O HTTP/1, HTTP/2, and URL fuzzing

This package uses the upstream H2O fuzz drivers. HTTP/1 and HTTP/2 inputs are sent by a client thread over a connected stream socket to H2O's accepted-connection path; H2O's event loop parses the request and handles or proxies it, and the client thread reads the result. The URL target calls H2O's URL parser directly.

Build the upstream `h2o-fuzzer-http1`, `h2o-fuzzer-http2`, and `h2o-fuzzer-url` targets with `./build.sh`. Run the HTTP drivers from the `source/` directory so the test document root resolves correctly. The prior 30-minute campaigns use these same targets and paths; direct-drive short replay details and exact scope are in `ACCEPTANCE.md`.


## Standard direct-drive entry

`./run.sh OUTDIR DURATION_SECONDS SEED` runs the HTTP/1 and HTTP/2 accepted-connection harnesses plus the URL parser, each for DURATION_SECONDS with separate logs/corpora. It builds missing targets automatically. The overall elapsed time is approximately three times the per-target duration.

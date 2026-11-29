# H2O HTTP parser baseline

Source is the official H2O repository at commit `d3e43fcf00c3e6b17826b95d2d362d646185918a`, archived in `upstream/h2o-d3e43fc.tar.gz` (SHA-256 `23706494c2ad840ff4786c4d18fd8438e369399afc98e5f6038c42cca71cf838`). The release tags are not maintained, so the commit and archive are the version lock.

The upstream CMake fuzz targets cover HTTP/1, HTTP/2, and URL parsing in process. No listener is started. Their unmodified upstream corpora are in `seeds/http1-corpus`, `seeds/http2-corpus`, and `seeds/url-corpus`; checksums are recorded in `seeds/SHA256SUMS.txt`.

Build with CMake 4.4.5 and Clang 21. The official archive includes OpenSSL development headers from Debian/Kali package 3.6.5-1, extracted under `/tmp` for this run. Formal fuzz runs, final corpus replay, and post-run smoke checks are recorded separately per target under `results/`.

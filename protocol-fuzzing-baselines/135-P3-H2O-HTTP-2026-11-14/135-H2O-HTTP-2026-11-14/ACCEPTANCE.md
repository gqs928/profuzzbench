# H2O HTTP parser acceptance

## Source and build

- Official repository commit: `d3e43fcf00c3e6b17826b95d2d362d646185918a`.
- Official source archive SHA-256:
  `23706494c2ad840ff4786c4d18fd8438e369399afc98e5f6038c42cca71cf838`.
- Compiler: Clang/Clang++ 21.1.8; CMake 4.4.5; LLVM libFuzzer 21 and
  AddressSanitizer.
- HTTP/1, HTTP/2, and URL targets were built from the unmodified upstream fuzz
  drivers. OpenSSL development headers and matching shared libraries came from
  Debian/Kali package 3.6.5-1 extracted under `/tmp`; no system package install
  was performed. Package hashes and exact configure details are recorded in
  `results/LOCK.txt` and the build logs.

## HTTP/1

The 60-second preflight took 123 seconds including corpus initialization and
completed 3,018 runs (`cov=2531`, `ft=11460`, 248 MiB RSS). The formal run
completed 49,060 runs in 1,801 seconds, at 27 exec/s average, with final
`cov=2558`, `ft=11722`, and 286 MiB peak RSS. Its engine corpus contained
1,888 units. Replay processed 2,198 files across the official, preflight, and
formal corpus directories and completed successfully; the merge retained
1,864 new corpus entries (`cov=2848`, `ft=11884`). The 100-run smoke completed
successfully (2,847 total inputs including corpus initialization) in 117
seconds. Malformed proxy requests emit upstream `proxy.c` I/O diagnostics;
these were not sanitizer findings.

## HTTP/2

The 60-second preflight took 66 seconds including corpus initialization and
completed 1,863 runs (`cov=1477`, `ft=6183`, 147 MiB RSS). The formal run
completed 60,309 runs in 1,801 seconds, at 33 exec/s average, with final
`cov=1495`, `ft=6266`, and 257 MiB peak RSS. Its engine corpus contained
1,069 units. Replay processed 1,413 files across the official, preflight, and
formal corpus directories and completed successfully; the merge retained
1,057 new corpus entries (`cov=1800`, `ft=6567`). The 100-run smoke completed
successfully (1,732 total inputs including corpus initialization) in 62
seconds.

## URL

The 60-second preflight completed 65,564,997 runs in 61 seconds (`cov=53`,
`ft=78`, 511 MiB RSS). The formal run completed 1,910,946,837 runs in 1,801
seconds, at 1,061,047 exec/s average, with final `cov=53`, `ft=77`, and 511
MiB peak RSS. Its engine corpus contained 37 units. Replay processed 101 files
across the official, preflight, and formal corpus directories and completed
successfully; the merge retained 37 entries (`cov=53`, `ft=77`). The 100-run
smoke completed successfully.

## Scope and limitations

All three targets call upstream in-process parser entry points and do not
start an HTTP listener. `ASAN_OPTIONS=detect_leaks=0` was used; AddressSanitizer
memory safety checks remained enabled. H2O's HTTP/1 harness uses local Unix
sockets and a mock upstream handler. Proxy I/O errors from malformed requests
are expected harness diagnostics; no sanitizer finding or crash artifact was
produced in the formal runs.

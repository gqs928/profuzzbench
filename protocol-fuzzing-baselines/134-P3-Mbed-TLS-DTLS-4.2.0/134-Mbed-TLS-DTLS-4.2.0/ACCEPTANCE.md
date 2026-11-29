# Mbed TLS 4.2.0 DTLS acceptance

## Source and build

- Official source archive SHA-256: `2bed9d713b4668f76553b097e72b8aa30bc8f112a940d7ae228d524bbde6ffea`.
- Target: upstream `programs/fuzz/fuzz_dtlsserver.c`, with
  `MBEDTLS_PLATFORM_TIME_ALT` enabled per the upstream fuzz profile.
- Compiler: Clang/Clang++ 21.1.8; CMake 4.4.5; LLVM libFuzzer 21 and
  AddressSanitizer.
- Build completed for `fuzz_dtlsserver`; configure and build logs are under
  `results/build/`.

## Runs and replay

The 60-second preflight completed 1,834,518 executions in 61 seconds,
reaching `cov=815` / `ft=1380` with 415 MiB peak RSS. The formal run completed
48,494,862 executions in 1,801 seconds (about 26,927 exec/s average), with
final `cov=836` / `ft=1514` and 416 MiB peak RSS. It ended normally with no
crash artifact or sanitizer finding.

The final formal corpus contains 833 files. The merge/replay pass processed
all 833 inputs successfully and found 259 corpus files adding 2,109 features
and 1,400 coverage edges in a fresh process. A 100-run post-run smoke against
the original upstream seed completed successfully; peak RSS was 257 MiB.

## Scope and limitations

The target exercises Mbed TLS's in-process DTLS server handshake and record
parser. It does not start a UDP listener or perform a live client/server
exchange. `ASAN_OPTIONS=detect_leaks=0` was used for the recorded runs; memory
safety checks from AddressSanitizer remain enabled. Run settings and the
libFuzzer corpus write behavior are documented in
`results/formal-30m/run-parameters.txt`.

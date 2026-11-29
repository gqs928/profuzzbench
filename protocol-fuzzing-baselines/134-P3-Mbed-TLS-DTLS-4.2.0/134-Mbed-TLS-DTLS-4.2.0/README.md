# Mbed TLS 4.2.0 DTLS baseline

This profile runs the upstream `programs/fuzz/fuzz_dtlsserver.c` entry point. It exercises the in-process DTLS server handshake and record parser; it does not create a UDP listener or perform a live client/server exchange. The official `dtlsserver` corpus is preserved as `seeds/dtlsserver`.

The source is the Mbed TLS 4.2.0 release archive, SHA-256 `2bed9d713b4668f76553b097e72b8aa30bc8f112a940d7ae228d524bbde6ffea`. Configuration enables `MBEDTLS_PLATFORM_TIME_ALT`, following the upstream fuzz profile. Build with Clang 21, AddressSanitizer, and libFuzzer by running `./build.sh` from this directory after CMake is available on `PATH`.

The build script extracts the official archive, compiles only `fuzz_dtlsserver`, and retains the exact configure and build logs under `results/build/`. Formal run settings, corpus replay, smoke check, and limitations are recorded in `ACCEPTANCE.md` after the run.

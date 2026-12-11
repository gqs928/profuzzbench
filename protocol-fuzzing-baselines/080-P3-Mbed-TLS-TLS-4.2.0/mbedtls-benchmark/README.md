# Mbed TLS 4.2.0 TLS server parser benchmark

This profile benchmarks Mbed TLS's upstream in-process `fuzz_server` target. It drives the TLS server handshake/state-machine parser from the official libFuzzer harness; it does not start a TCP listener.

The source archive is the official Mbed TLS 4.2.0 release archive. Its SHA-256, target path, compiler settings, and image identity are recorded in `source/PROVENANCE.txt` and `build-evidence/`. The seed is copied unchanged from the same release's `programs/fuzz/corpuses/server` directory. `seeds/README.md` records its origin and digest.

The 60-second preflight and 1,800-second formal run use the same image, one CPU, ASan, a 2,048 MiB RSS limit, a 1-second per-input timeout, and the upstream-recommended 1,048,575-byte input limit. The formal runner preserves the libFuzzer log, mutated corpus, and crash artifacts under `results/formal-30m/`. The AFL++ attempts are retained as diagnostics only and are not included in the reported formal result.

Interpret `cov` and `ft` only as libFuzzer counters/features. This profile does not provide server readiness, listener, AFLNet stability/bitmap, or network queue-replay metrics. The run log is the source of truth for execution count, elapsed time, coverage counters, peak RSS, warnings, and outcome.

## Standard run entry

Build the container with `./build.sh`, then run the in-process campaign with `./run.sh OUTDIR DURATION_SECONDS SEED`. For example: `./run.sh ./results/run-30m 1800 1`. The seed is passed to libFuzzer; this target remains the upstream TLS parser fuzzer, with no TCP listener.

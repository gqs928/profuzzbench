# Build notes

The final formal campaign used image `freeradius-tacacs-v4-development:2a193ce`, built from this Dockerfile and the pinned FreeRADIUS source archive. The build lock, configure log, Clang version, and LLVM version are recorded under `results/formal-1800s/`.

Compatibility details encountered while adapting the upstream build:

- Ubuntu 24.04 needs `libkqueue-dev` for the Linux configuration path used by this checkout.
- The generated `build/autoconf.mk` had empty macro values that GNU make treated as malformed assignments; the build step normalizes generated `AC_*` entries to `:=` without changing the upstream decoder.
- The base image already has UID 1000, so the benchmark reuses that account for writable result mounts.
- When `FR_DICTIONARY_DIR` is set, the target loads its built-in dictionary from that directory; the harness must omit the target's `-D` option or it can leak into libFuzzer's positional arguments.

Only the final image was used for the formal run. Intermediate failed build logs and caches are not part of the delivery; the source, Dockerfile, final toolchain lock, configuration log, and run evidence are retained for reproducibility.

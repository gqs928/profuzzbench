# Build environment recorded for direct-drive acceptance

- NTPsec source: 1.2.6; source archive SHA-256 is in formal run metadata.
- Clang: Debian clang 21.1.8 (7+b1).
- GCC used by NTPsec configure probes: 15.3.0.
- Configure options: `--disable-doc --disable-manpage --disable-nts --enable-pylib=none`.
- Fuzzer/replay instrumentation: Clang `-fsanitize=address,undefined`; fuzz target also uses `-fsanitize=fuzzer`.
- Build prerequisites added to the host for configure: `bison`, `pkg-config`, `libssl-dev`.

- Source authenticity: the preserved release checksum has a good NTPsec signature; the release archive detached signature verifies; the signed checksum content matches the preserved checksum file; SHA-256 is recorded in formal metadata.

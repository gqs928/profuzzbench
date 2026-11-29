# Acceptance: Samba 4.25.1 LZXpress Decoder

- **Source:** official Samba 4.25.1 release archive; SHA-256 `7f367545bca69aa96897628f82f0f04d4b66b3bcb36cb978b9bb952c4b4c428d`.
- **Target and scope:** Samba's upstream `lib/compression/lzxpress.c:lzxpress_decompress()` called through `fuzz/fuzz_lzxpress.c`. This covers the LZXpress decompressor only, not SMB framing, negotiation, session state, or a Samba server.
- **Build adaptation:** full Waf configuration failed because its older Python tooling attempted Latin-1 encoding of this non-ASCII workspace path. The decoder source was compiled directly with a small libFuzzer entry point. Details are retained in `results/build-limitation.log`; `results/build.log` is empty because the full configuration did not emit a useful build log.
- **Toolchain:** Clang 21, libFuzzer, ASan, and UBSan.
- **Preflight:** 62 seconds; 15,748 executions; 254 executions/second; peak RSS 257 MiB. Evidence: `results/preflight.log`.
- **Seed replay and smoke:** 60 upstream seed inputs replayed; the initial 100-iteration smoke completed. The corrected post-run smoke used 8 copied seeds and completed exactly 100 runs. Evidence: `results/replay-seeds.log`, `results/smoke-100.log`, and `results/smoke-100-post-seeds.log`.
- **Formal run:** 1,802 seconds; 2,320,352 executions; 1,287 executions/second; final `cov=63`, `ft=354`; 472 new units; peak RSS 477 MiB; exit code 0. Evidence: `results/formal/run.log`.
- **Final corpus replay:** 618 files replayed in 619 executions, including the libFuzzer initialization unit; exit code 0. No sanitizer report occurred. Evidence: `results/replay-final-corpus.log`.
- **Findings:** no crash artifact or ASan/UBSan report in the formal run, final corpus replay, or post-run smoke.
- **Containers/images:** no container or image was created; Docker daemon was unavailable.

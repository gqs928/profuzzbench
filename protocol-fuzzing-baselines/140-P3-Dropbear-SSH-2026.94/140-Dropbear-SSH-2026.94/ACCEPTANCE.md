# Acceptance: Dropbear SSH 2026.94

- **Source:** official Dropbear 2026.94 archive; SHA-256 `e098034a843699200c8c977a991fff73159735bf795d5f72ef672c41a6b1ae81`. The detached signature is present, but `gpg --verify` could not check it because the public key is unavailable locally.
- **Target and scope:** upstream `fuzzer-preauth_nomaths`, covering pre-authentication SSH packet and key-exchange processing. Password authentication support was disabled because the required crypt development interface is unavailable; this does not cover a complete server session.
- **Tooling:** Clang 21, libFuzzer, AddressSanitizer, and UndefinedBehaviorSanitizer.
- **Formal run:** 1,802 seconds; 6,407,821 executions; 3,555 executions/second; final `cov=2857`, `ft=17204`; peak RSS 542 MiB. Evidence: `results/formal/run.log`.
- **Corpus and smoke:** final corpus replay completed 337 executions. The corrected post-run smoke used 8 seed inputs and completed exactly 100 runs; it reproduced the four UBSan classes listed below. Evidence is in `results/replay-final-corpus-nomaths.log` and `results/smoke-100-post-nomaths-seeds.log`.
- **Sanitizer findings:** UBSan reported four distinct source locations during the formal run: indirect-call type mismatches in `src/common-kex.c:375`, `src/packet.c:647`, and `src/packet.c:630`, plus a misaligned `LTC_FAST_TYPE` load in `src/modes/ctr/ctr_encrypt.c:63`. The same classes appeared during corpus replay and smoke. These findings are retained; the run is not sanitizer-clean.
- **Containers/images:** no container or image was created; Docker daemon was unavailable.

The numbers describe this in-process pre-authentication target and are not full SSH server throughput.

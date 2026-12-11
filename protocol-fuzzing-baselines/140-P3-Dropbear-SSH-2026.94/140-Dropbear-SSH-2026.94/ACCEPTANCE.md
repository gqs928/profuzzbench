# Acceptance: Dropbear SSH 2026.94

- **Source:** official Dropbear 2026.94 archive; SHA-256 `e098034a843699200c8c977a991fff73159735bf795d5f72ef672c41a6b1ae81`. The detached signature is present, but `gpg --verify` could not check it because the public key is unavailable locally.
- **Target and scope:** upstream `fuzzer-preauth_nomaths`, covering pre-authentication SSH packet and key-exchange processing. Password authentication support was disabled because the required crypt development interface is unavailable; this does not cover a complete server session.
- **Tooling:** Clang 21, libFuzzer, AddressSanitizer, and UndefinedBehaviorSanitizer.
- **Formal run:** 1,802 seconds; 6,407,821 executions; 3,555 executions/second; final `cov=2857`, `ft=17204`; peak RSS 542 MiB. Evidence: `results/formal/run.log`.
- **Corpus and smoke:** final corpus replay completed 337 executions. The corrected post-run smoke used 8 seed inputs and completed exactly 100 runs; it reproduced the four UBSan classes listed below. Evidence is in `results/replay-final-corpus-nomaths.log` and `results/smoke-100-post-nomaths-seeds.log`.
- **Sanitizer findings:** UBSan reported four distinct source locations during the formal run: indirect-call type mismatches in `src/common-kex.c:375`, `src/packet.c:647`, and `src/packet.c:630`, plus a misaligned `LTC_FAST_TYPE` load in `src/modes/ctr/ctr_encrypt.c:63`. The same classes appeared during corpus replay and smoke. These findings are retained; the run is not sanitizer-clean.
- **Containers/images:** no container or image was created; Docker daemon was unavailable.

## Direct SSH server path follow-up (2026-12-07)

- Built official Dropbear 2026.94 `dropbear` and `dropbearkey` separately from the sanitizer/libFuzzer build tree, using the official archive extracted under an ASCII `/tmp` path. Password authentication was disabled in `localoptions.h` because `crypt()` development support is unavailable; public-key authentication remains configured. The first link attempt in the fuzz build tree failed because its static crypto objects were sanitizer/libFuzzer-instrumented; that failure is retained in `results/direct-server-build-failed.log`.
- The server is bound to `127.0.0.1:2222`. An OpenSSH client completed identification and key exchange and stopped at the expected public-key authentication rejection.
- **Short direct-drive check:** Paramiko 4.0.0 varied supported SSH KEX, host-key, and cipher preferences over loopback TCP for five seconds. All 98/98 connections completed SSH identification and KEX; 0 timeout, connection, or handshake errors. Evidence: `results/direct-ssh-preflight-5s-20261207/paramiko-r2.jsonl.summary.json`.
- **Formal service-path run:** 1,800 seconds over loopback TCP; 34,712 client connections, 34,711 completed SSH identification and key exchange, 0 timeouts, 0 connection errors, and 1 `SSHException: Error reading SSH protocol banner` (retained as observed). Negotiated profile was `SSH-2.0-dropbear_2026.94:none:aes128-ctr`. Evidence: `results/direct-ssh-formal-30m-20261207/events.jsonl.summary.json` and `summary.stdout.json`.
- The ordinary server is not sanitizer-instrumented; the Paramiko driver supplies protocol variation but no source coverage feedback. The original in-process formal run and its four UBSan diagnostic classes remain independent evidence.

The numbers describe this in-process pre-authentication target and are not full SSH server throughput.


## Package-level entry check (2026-12-11)

`./run.sh OUTDIR DURATION_SECONDS SEED` builds the official standalone Dropbear 2026.94 server and key when no prebuilt paths are supplied, binds it to loopback, runs the Paramiko peer, then stops the server and removes its temporary build. The 2-second check completed 40/40 SSH identification and key exchanges with 0 timeouts, connection errors or handshake errors. The existing 1,800-second service campaign and the separate in-process fuzzer's four UBSan classes remain unchanged.

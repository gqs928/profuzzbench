# Heimdal 7.8.0 Kerberos KDC request dispatcher — acceptance

## Version and scope

The primary direct-drive target is Heimdal 7.8.0's production KDC dispatcher, `krb5_kdc_process_request`, which routes each fuzz input through the production KDC service handlers. The harness supplies loopback peer metadata and collects the generated reply in-process. It does not open a UDP/TCP listener or complete an authenticated Kerberos exchange. The official Heimdal release archive is `source/heimdal-7.8.0.tar.gz`, SHA-256 `fd87a207846fa650fd377219adc4b8a8193e55904d8a752c2c3715b4155d8d38`; it matches the release source hash. Heimdal 7.8 was the latest release shown on the official release page when checked on 2026-11-15.

The accepted 30-minute run described below is the earlier ASN.1 decoder profile and is retained as historical component evidence; it does not cover the KDC dispatcher. The new dispatcher campaign and its direct-input replay are recorded separately below. `cov` and `ft` are libFuzzer counters/features, not source-line coverage.

## Build and seed decisions

The image uses Ubuntu 24.04, Clang 17, libFuzzer, and AddressSanitizer. Configure pins `ac_cv_funclib_crypt=-lcrypt`. Heimdal's full top-level build reaches an unrelated `libkrb5` link failure (`rk_getpwnam_r`); the harness links only the dependency closure required by the selected decoder: generated headers, `roken`, `vers`, `com_err`, and `asn1`. The configure/build log and all attempts are retained under `results/build-attempt-*.log`.

The generated code tools need `ASAN_OPTIONS=detect_leaks=0` during build steps, so that setting is scoped only to those build commands. The final fuzzer runs with AddressSanitizer enabled and default runtime leak checking. The final image build checks that `ASAN_SYMBOLIZER_PATH` is executable and that the target has no unresolved shared libraries.

The four seed inputs come from Apache Kerby 2.1.2 official codec tests: AS-REQ, TGS-REQ, and two PKINIT AS-REQ messages. Kerby's test helper decodes the two ASCII-hex fixtures to the exact DER bytes supplied to its decoder; those bytes are stored unchanged here. No fields were synthesized, and reply messages were excluded because this target accepts KDC requests. Per-file lengths and hashes are in `seeds/cross-implementation/kerby-2.1.2/SEED_MANIFEST.tsv` and `SHA256SUMS.txt`.

## KDC dispatcher short check and finding

The dispatcher harness calls `krb5_kdc_process_request` for each input. Counters distinguish inputs, inputs claimed by a KDC service handler (`return != -1`), and non-empty replies. The 10-second diagnostic run with LeakSanitizer disabled completed 780,128 inputs (cov=1461, ft=1934), of which 42,679 were claimed and produced replies; exit status 0, no ASan error or crash artifact. This diagnostic run is not a sanitizer-clean acceptance because leak checking was disabled.

The separate LeakSanitizer-enabled run stopped after 29,229 executions with exit status 77 and a reproducible 7-byte leak in `decode_PA_FX_FAST_REQUEST`, reached from `_kdc_fast_unwrap_request` via `_kdc_as_rep`, `kdc_as_req`, and `krb5_kdc_process_request`. The minimized artifact is `results/kdc-dispatcher-smoke-r2-20261209/artifacts/leak-5992250ebf012298912331728d5b74ff12efc618`. This is retained as a target finding; it is not suppressed or represented as a clean pass.

The packaged `run.sh` entry was rebuilt and exercised for 11 seconds: 737,007 calls, 37,281 claimed requests and replies, exit 0, and no artifact on that run. A new process replaying the exact saved leak sample with LeakSanitizer enabled exited 77 and reproduced the same 7-byte allocation at `decode_PA_FX_FAST_REQUEST` line 17443, with the call stack continuing through `_kdc_fast_unwrap_request`, `_kdc_as_rep`, `kdc_as_req`, and the production dispatcher. The nondeterministic short run does not erase this exact sample reproduction.

The new 30-minute dispatcher campaign ran from `2026-12-10T04:12:53.085800041Z` through `2026-12-10T04:42:54.742123652Z` (1,801 engine seconds). It completed with exit status 0, 121,789,878 executions, 1,663 new units, `cov=1740`, `ft=2427`, and peak RSS 530 MiB. The container was not OOM-killed. AddressSanitizer reported no error; LeakSanitizer was disabled for this campaign, so the separately reproduced 7-byte leak remains an unresolved finding and prevents calling the result sanitizer-clean.

A fresh-process replay loaded all 488 persisted formal corpus files and completed 503 dispatcher calls (`-runs=488` includes libFuzzer's initial corpus pass plus its run budget), with 210 service-handler claims and 209 non-empty replies, exit 0, no ASan artifact. LeakSanitizer was disabled for replay for the same reason. The independent LeakSanitizer-on short run remains the leak reproducer. Replay logs, corpus, commands, statuses, and run metadata are under `results/kdc-dispatcher-formal-30m-20261209/`.

## Preflight

The accepted 60-second preflight completed with exit status 0: 8,603,622 executions, `cov=630`, `ft=1020`, and no crash artifact. Its command, timestamps, log, and runner status are in `results/preflight-60s.*` and `results/preflight-60s/`.

## Formal 30-minute run

The accepted run used one CPU, a 3 GiB container memory limit, no network, `-max_total_time=1800`, `-max_len=1048575`, `-timeout=5`, and `-rss_limit_mb=2048`. The engine reported 1,801 seconds; the detached container ran for 1,801.454 seconds from `2026-11-15T15:14:13.507161715Z` to `2026-11-15T15:44:14.960767215Z`.

- Executions: 230,773,685 (128,136 per second average)
- New units: 1,714
- Final libFuzzer feedback: `cov=663`, `ft=1127`
- Peak RSS: 612 MiB
- Container and fuzzer exit status: 0; OOM: false
- ASan/crash artifacts: 0
- Final libFuzzer corpus: 360 entries / 148 KiB; the on-disk directory retains 361 files including all four original seed filenames

The raw timestamped console log is `results/formal-30m.host-console.log`; the final container inspection, timing, status, metrics JSON, and per-file corpus manifest are beside it. No crash/ASan summary markers were present in the formal log.

Two earlier foreground attempts were incomplete because the execution session stopped them at about 999 seconds. They remain under `results/formal-30m-interrupted-20261115-1428/` and `results/formal-30m-incomplete-foreground-20261115-1445/`, marked as diagnostics and excluded from the accepted results.

## Corpus merge/replay

A separate libFuzzer `-merge=1` pass replayed the 361 on-disk formal inputs without modifying the original corpus. It exited 0, emitted no artifact, and retained 291 minimized corpus files with `cov=663` and `ft=1127`. The command, timestamps, status, output log, summary, and per-file hashes are saved under `results/formal-30m/` and `results/formal-30m.merged-corpus-manifest.tsv`.

## Cleanup

Before removal, the candidate ZIP passed CRC validation and had SHA-256 `bbd2d9a320d7ef694d031a612fd6056619b218dc257089e688e1ab2aa33d01b3`. The exited formal container `08f496af81d67d6c9a9766611c3ce6a10c63caaa89d9c97018056f0ad7f86abf` and exact image ID `sha256:e31b2e1ac9fff765a70c427ca483a4c1a7af70a49ae64dd7051cdced01021b50` (`codex-heimdal-7.8.0:baseline`, 1,055,879,045 bytes) were removed. Follow-up inspection confirmed the container, tag, and image ID were gone, while the shared `ubuntu:24.04` base image (`sha256:7da97f743f397971f35dd21cd2d19a7da070a150e0cfa3eda559e71891ec7533`) remained. Docker's image accounting changed from 1.472 GB to 494.4 MB.

A description-filtered BuildKit cleanup removed four non-shared Heimdal build-cache records; Docker reported 79.95 MB removed, and the cache accounting changed from 3.334 GB to 3.254 GB. Some Heimdal-related private cache records remain. A further exact-cache cleanup command could not be run because automatic approval review hit the account usage limit; no global prune or approval bypass was used. All before/after inventories and command output are under `results/build-evidence/cleanup-20261115/`.

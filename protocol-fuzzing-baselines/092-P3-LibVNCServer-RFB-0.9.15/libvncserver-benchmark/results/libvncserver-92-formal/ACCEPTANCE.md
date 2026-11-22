# LibVNCServer RFB parser baseline acceptance

## Target and inputs

- Version: upstream LibVNCServer 0.9.15; the source archive SHA-256 is recorded in `build-lock.txt`.
- Target: upstream `test/fuzz_server.c`, an in-process RFB server-state-machine parser harness built with LLVM libFuzzer and AddressSanitizer. It starts no network listener.
- Toolchain: Ubuntu Clang 18.1.3, CMake 3.28.3, and Python 3.12.3.
- The fixed seed manifest contains 12 RFB client byte streams covering versions 3.3, 3.7, and 3.8, common client messages, and truncation boundaries. All 12 passed preflight; the pre- and post-run SHA-256 checks passed.
- The formal runner recorded exactly 12 initial seeds before fuzzing. The corpus directory then grew during fuzzing; `initial-files.txt` preserves the initial names separately.

## Accepted formal run

The wrapper ran for 1,801 seconds, the libFuzzer process exited 0 after 1,801 seconds, and the peak RSS was 412 MiB. Final counters were 4,265,804 executions, `cov=640`, `ft=2773`, and 983 corpus entries before merge. These libFuzzer feedback counters are not source-line coverage.

Corpus merge exited 0 and produced 813 retained files from 995 campaign corpus files. The merged corpus passed the 1,000-run post-smoke (exit 0). No crash, timeout, or OOM artifacts were saved.

The upstream harness's per-input logging was disabled through the documented upstream `rfbLogEnable(0)` API during one-time harness initialization. This avoids unbounded log growth while preserving libFuzzer's own campaign statistics and input handling.

## Excluded attempts

Two earlier attempts are excluded from the accepted counters: one was stopped after upstream per-input logging expanded to roughly 3.1 GB; another had non-seed documentation files mixed into its input corpus. The accepted runner fixes both issues with quiet target logging and a manifest-driven 12-seed gate. These diagnostic attempts remain in the working tree and are not part of this ZIP's accepted result.

## Docker cleanup

The completed-run container and dedicated profile image were removed after verifying the accepted outputs. Exact IDs and before/after Docker storage measurements are recorded in `docker-cleanup.txt`; the shared Ubuntu base image was retained.

This protocol package contains no per-protocol experience entry. Reusable automation-framework lessons belong only in the central `基准化经验库.md`.

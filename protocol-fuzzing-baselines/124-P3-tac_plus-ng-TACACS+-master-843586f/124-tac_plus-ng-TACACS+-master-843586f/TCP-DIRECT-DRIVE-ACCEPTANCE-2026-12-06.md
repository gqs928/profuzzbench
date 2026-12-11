# 124 tac_plus-ng TACACS+ TCP 直接驱动验收（2026-12-06）

## 范围

目标是锁定 tac_plus-ng commit `843586f39e706ccc502a034c013ac7e85d8e9b7f` 的 TACACS+ authen/author/accounting packet validators。Persistent loopback TCP endpoints transport a length-prefixed input to the same validators called by the existing fuzz profile. This proves that each fuzzer input crosses TCP into the target's packet validators. It does not start the complete daemon, its listener, or authentication/backend state machine.

## 短测

`results/tcp-preflight-direct-5s-20261206/`

- 6 seconds; 140 fuzzer executions and TCP frames.
- Validators accepted 28 and rejected 112; libFuzzer `cov=43`, `ft=51`, 6 new units; peak RSS 34 MiB.
- Fuzzer and final corpus replay exit 0; replay reported 13 body accepted and 15 body rejected; no ASan/UBSan/LSan finding.
- The earlier `tcp-preflight-5s-20261206` enabled libFuzzer fork mode: its child performed fuzzing but parent counters stayed at zero. It is preserved as a harness diagnostic and not used as acceptance evidence.

## TCP formal campaign

`results/tcp-formal-30m-direct-20261206/`

- 1,800 seconds; 40,374 fuzzer executions and TCP frames.
- Validators accepted 870 and rejected 39,504; `cov=43`, `ft=72`; 94 new units; peak RSS 68 MiB.
- Fuzzer exit 0. Final replay of 59 corpus files: 14 body accepted, 45 rejected, zero outside-target-seam cases or infrastructure errors; replay exit 0.
- No ASan, UBSan, or LeakSanitizer report. A long frame briefly delayed progress during the run; the fuzzer's 5-second per-input timeout remained enabled, and the fixed duration completed normally.
- Existing 1,837-second / 1,229,589,076 execution formal result remains as the original in-process validator campaign. The TCP campaign is separate. `-fork=1` and `-ignore_crashes=1` were removed for direct campaign so parent TCP counters are meaningful and crashes remain visible.

## Build and cleanup

The local Ubuntu 24.04 image digest was used because the Docker Hub registry denied the pinned source digest request. Dependency installation and instrumented build completed. Campaign containers use `--rm`; the target image was deleted after result packaging. See `results/CLEANUP.txt`.

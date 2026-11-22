# Acceptance record — recommendation #104

## Target and scope

- Implementation: Valkey project 9.1.3, marked Latest on the official release page checked 2026-11-18. Source commit: `29173b67508b2de4c0f0ed551f3b47cf19fc3ca8`.
- Build/runtime: Ubuntu 24.04, Linux x86-64; `BUILD_TLS=no USE_SYSTEMD=no MALLOC=libc`; `MAKE_JOBS=1` for both Valkey and AFLNet.
- Protocol: plaintext Redis RESP2/RESP3 on loopback `127.0.0.1:6379`.
- Fuzzer: AFLNet commit `0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732`, Redis parser enabled with `-P REDIS`, response-state feedback with `-E`, and dumb mode `-n`. Each testcase used a fresh Valkey process and private temporary data directory; persistence was disabled. The formal container had no network and was limited to 1,200 MiB RAM/swap.
- Coverage: Valkey was not coverage-instrumented. `paths_total` is AFLNet response-state feedback; `bitmap_cvg=0.00%` is not source coverage. `stability=100.00%` is the fuzzer's feedback-stability estimate, not a claim that each input gets a response.
- Excluded: TLS, cluster/replication traffic, and non-RESP endpoints.

## Formal run

The effective timer started at the patched AFLNet state-aware-loop marker `AFLNET_MUTATION_START`, after startup/calibration and seed replay. The runner requested 1,800 seconds and measured **1,800.160 seconds**. `duration-control.json` records stop reason `requested_mutation_duration`, the wrapper's intended SIGINT, no external signal, and AFLNet exit code 0. Wrapper wall time was 1,986.468 seconds; the enclosing monotonic measurement was 1,986.507 seconds. Those wall-time values include preparation and shutdown and are not the effective fuzz duration.

| AFLNet statistic | Result |
|---|---:|
| Executions | 587 |
| Executions/sec | 0.37 |
| Total paths / paths found | 45 / 28 |
| Cycles completed | 0 |
| Reported stability | 100.00% |
| Bitmap feedback | 0.00% |
| Unique crashes / hang candidates | 0 / 60 |
| Peak RSS | 7 MiB |

Seventeen SHA-256-locked deterministic seed files passed pre- and post-run checks. Three fresh-process RESP2/RESP3 smoke runs passed after the campaign.

## Preflight

The accepted preflight measured **30.034 seconds** of mutation and exited cleanly. Its total wrapper wall time was 216.584 seconds because AFLNet first calibrated the 17 seeds. Forty-four samples were replayed (77 requests, 70 replies); the empty hang-candidate set was recorded as a successful empty classification, and three post-smoke runs passed.

An earlier preflight used the same 30-second mutation duration and produced 44 queue samples, but its wrapper exited 24 after triage because the helper incorrectly treated zero hang candidates as a failure. That attempt did not complete its post-smoke or post-seed checks and is retained separately under `evidence/valkey-104-preflight-empty-hang-triage-bug/`; it is not counted as an accepted preflight. The helper was fixed to treat zero candidates and zero session errors as success, the prior exact image was removed, and the complete preflight was repeated with the corrected image.

## Queue replay and hang-candidate classification

All **125** samples across the raw queue, replayable queue, and new response-state paths were replayed against fresh Valkey processes using a **6-second** receive timeout. The pass sent 270 requests and received 222 replies, including 92 Redis error replies; 48 samples had a receive event (40 timeouts and 8 server-closed/EOF events). No sample was omitted, and the Valkey process remained alive after every sample.

All **60 AFLNet hang candidates** were replayed separately, each against a fresh Valkey process with a six-second response window. Fifty-nine produced no response within the window and one produced a response. The Valkey process remained alive in all 60 cases, with no triage session errors. These are reproducible response-state candidates, not confirmed crashes or verified implementation defects.

## Reproduction and provenance

The package includes the deterministic seed generator and corpus, pinned Valkey source archive and AFLNet adapter patches, parser test, build/runtime locks, preflight logs, formal campaign outputs, all queue and hang-candidate replay records, and smoke transcripts. The formal image was `sha256:397849ed283189b1e54e1ecf9476a4bb406ca0021529568fea6729b0ba076ad2`; the build base image was `sha256:7da97f743f397971f35dd21cd2d19a7da070a150e0cfa3eda559e71891ec7533`.

After an initial package passed archive CRC and internal SHA-256 verification, the exact `valkey-benchmark:9.1.3` image was removed. No containers were present, the shared Ubuntu base image was retained, and no global prune was run; see `evidence/cleanup-record.txt`.

Framework-oriented lessons are maintained only in the aggregate `基准化经验库.md`, outside this protocol ZIP.

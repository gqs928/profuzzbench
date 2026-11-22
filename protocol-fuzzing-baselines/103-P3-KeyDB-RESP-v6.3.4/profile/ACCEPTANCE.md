# Acceptance record — recommendation #103

## Target and scope

- Implementation: Snap Inc. KeyDB v6.3.4, marked Latest on the official release page checked 2026-11-18. Source commit: `7e7e5e57d25fe246a8201f0acf5e7363c0bf1e14`; RocksDB submodule: `444b3f4845dd01b0d127c4b420fdd3b50ad56682`.
- Runtime/build: Ubuntu 24.04, Linux x86-64; `BUILD_TLS=no USE_SYSTEMD=no MALLOC=libc`.
- Protocol: plaintext Redis RESP2/RESP3 on loopback `127.0.0.1:6379`.
- Fuzzer: AFLNet commit `0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732`, Redis parser enabled with `-P REDIS`, response-state feedback with `-E`, and dumb mode `-n`. Every testcase used a fresh KeyDB process and private temporary data directory; RDB/AOF persistence was disabled. The formal container had no network.
- Coverage: KeyDB was not coverage-instrumented. AFLNet's response-state paths are black-box feedback; `bitmap_cvg=0.00%` is not source coverage. `stability=100.00%` is the fuzzer's feedback-stability estimate, not a claim that every input receives a response.
- Excluded: TLS, cluster/replication traffic, and non-RESP endpoints.

## Formal run

The effective mutation timer began at the patched AFLNet state-aware-loop marker `AFLNET_MUTATION_START`, after target calibration and seed replay. The runner requested 1,800 seconds and measured **1,800.085 seconds**. `duration-control.json` records the stop reason `requested_mutation_duration`, an intentional wrapper SIGINT, no external signal, and AFLNet exit code 0. It records 1,987.885 seconds of wrapper wall time; the outer campaign monotonic measurement is 1,987.924 seconds because the two timers have slightly different boundaries. Neither wall-time number is the effective fuzz duration.

| AFLNet statistic | Result |
|---|---:|
| Executions | 709 |
| Executions/sec | 0.42 |
| Total paths / paths found | 60 / 43 |
| Cycles completed | 0 |
| Reported stability | 100.00% |
| Bitmap feedback | 0.00% |
| Unique crashes / hang candidates | 0 / 29 |
| Peak RSS | 13 MiB |

Seventeen SHA-256-locked deterministic seed files passed checksum checks before and after the campaign. Three fresh-process RESP2/RESP3 smoke runs passed after the campaign.

## Queue replay and hang-candidate classification

All **170** samples across the raw queue, replayable queue, and new response-state paths were replayed against fresh KeyDB processes using a **6-second** receive timeout. The pass sent 376 requests and received 347 replies, including 117 Redis error replies; 29 samples had a receive event (15 timeouts and 14 server-closed/EOF events). No sample was omitted, and the KeyDB process remained alive after all 170 samples.

All **29 AFLNet hang candidates** were separately replayed, each with a fresh KeyDB process and the same six-second response window. All 29 produced no response within that window, but the KeyDB process remained alive in all 29 cases; there were no triage session errors. These are reproducible no-response candidates, not confirmed process crashes or verified implementation defects.

The first triage-helper invocation replayed all 29 samples but failed before writing its summary because the helper omitted an import. Its logs are retained under `hang-triage-6s-incomplete-summary-script/` for provenance and are excluded from the result above. After fixing the helper and running the complete pass again, the authoritative summary was written to `hang-triage-6s/hang-triage-summary.json`.

## Reproduction and provenance

The package contains the deterministic seeds and generator, pinned KeyDB source archive and AFLNet adapter patches, parser test, build/runtime locks, formal fuzzer output, preflight evidence, complete queue replay, hang-candidate replay, and smoke transcripts. `formal-runtime-profile-snapshot/` and `formal-runtime-locks-snapshot/` are copied from the exact image used for the formal run. The formal image ID was `sha256:946ae217c04aaf17525fd13e3f450b4e6e924a3416d5f9c53bbb46727aea6237`.

The post-run replay timeout setting and triage helper were added or corrected after the formal image was built. The current triage helper also treats an empty candidate directory with zero session errors as a successful empty result. These helper changes did not alter the target binary, AFLNet binary, formal campaign, or its measured duration. The exact formal image runtime hashes are preserved in the runtime snapshot; the post-run tools are included in the current profile for reproducibility.

Framework-oriented lessons are maintained only in the aggregate `基准化经验库.md`, outside this protocol ZIP.

After the ZIP passed CRC and internal SHA-256 verification, the exact dedicated image above was removed with `docker image rm`; no dependent containers remained. No global image or build-cache prune was used. The cleanup record is in `evidence/keydb-103-formal/cleanup-record.txt`.

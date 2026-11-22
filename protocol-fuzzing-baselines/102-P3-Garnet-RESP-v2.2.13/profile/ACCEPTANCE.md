# Acceptance record — recommendation #102

## Target and scope

- Implementation: Microsoft Garnet v2.2.13, official release marked **Latest** on 2026-11-18. The official release identifies tag commit `2572760`; the checked-out source and built runtime lock the full commit `257276057e9e8ae6c7b9cf24fad458bcbbe3f8df`.
- Runtime: .NET SDK 10.0.404 / runtime 10.0.15, Ubuntu 24.04, Linux x86-64.
- Protocol: RESP2/RESP3 over plaintext TCP loopback, `127.0.0.1:6379`.
- Fuzzer: AFLNet commit `0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732`, RESP parser enabled with `-P REDIS`, state feedback `-E`, `-n` mode. Each testcase used a fresh Garnet process and temporary data directory; AOF/persistence were disabled and the container had no external network.
- Coverage: Garnet itself was not coverage-instrumented. AFLNet response-state paths are black-box feedback; `bitmap_cvg=0.00%` is not source coverage. `stability=100.00%` is the fuzzer's reported feedback stability, not a claim that every protocol input receives a response.
- Excluded: TLS, cluster and replication traffic, modules, and non-RESP endpoints.

## Formal run

The measured mutation timer started on the patched AFLNet state-aware-loop marker, after calibration. The runner requested 1,800 seconds and measured **1,800.042 seconds**; total runner wall time was 1,987.085 seconds. Stop reason was `requested_mutation_duration`, the wrapper sent SIGINT, AFLNet exited 0, and `fuzzer-exit-code.txt` is 0. The formal interval in `run-start-utc.txt`/`run-end-utc.txt` includes startup and calibration and must not be used as the mutation timer.

| AFLNet statistic | Result |
|---|---:|
| Executions | 831 |
| Executions/sec | 0.54 |
| Total paths / paths found | 48 / 31 |
| Cycles completed | 0 |
| Reported stability | 100.00% |
| Bitmap feedback | 0.00% |
| Unique crashes / hang candidates | 0 / 43 |
| Peak RSS | 82 MiB |

The run produced 48 queue inputs, 48 replayable queue samples, 38 new response-state samples, and 43 replayable-hang candidates. Seventeen SHA-256-locked seed files passed checksum validation before and after the campaign. Three fresh-process RESP2/RESP3 smoke runs passed after the campaign.

## Queue replay and hang-candidate classification

All **134** queue/replayable samples were replayed against fresh Garnet processes, with no omitted samples. A second pass used a 6-second response window, matching and exceeding AFLNet's 5-second testcase timeout. It recorded 348 requests sent, 294 responses, and 70 Redis error replies. Fifty-four samples had a transport or no-response event: 25 had no response within six seconds and 29 had a connection reset/close. No session failed to start, and Garnet's process remained alive after every sample. The longer-window pass preserved the 25 timeouts; one early EOF was classified as a connection reset/close on the second pass.

The **43 AFLNet hang candidates** were separately replayed, each against a fresh process with a 6-second response window. All 43 produced no response within that window, but the Garnet process remained alive in all 43 cases. Forty candidate request frames did not parse as complete RESP frames under the profile parser; the remaining three were response-shaped or malformed RESP lines rather than valid client commands. These are reproducible no-response candidates, not confirmed process crashes or verified implementation defects. Their source inputs, logs, per-sample records, and classification are in `evidence/garnet-102-formal/`.

## Reproduction and provenance

The package contains the generated seed corpus and generator, AFLNet source archive and adapter patches, target source archive and runtime assemblies, build/runtime locks, formal fuzzer output, preflight evidence, both queue-replay passes, hang-candidate replay records, and smoke transcripts. `RUNTIME-SHA256SUMS` records the actual formal image's runtime scripts. The later hang-triage image added an optional replay-timeout setting and `triage_hangs.py`; neither change altered nor restarted the formal fuzz run. The formal image ID was `sha256:3f71457aef3b3b7a7ff6154e71fddb04d9e8b2936413a56624ca5fdcea1db852`.

The protocol-specific evidence is packaged here. Framework-oriented lessons are maintained only in the aggregate `基准化经验库.md`, outside this ZIP.

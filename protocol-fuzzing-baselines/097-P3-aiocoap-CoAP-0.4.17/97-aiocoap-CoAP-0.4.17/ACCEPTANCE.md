# aiocoap 0.4.17 CoAP baseline acceptance

## Target and version

- Upstream implementation: aiocoap 0.4.17, the current stable PyPI release checked on 2026-11-17: <https://pypi.org/project/aiocoap/>
- Target: `aiocoap.message.Message.decode(bytes)` for a single CoAP datagram. This is an offline parser baseline; it does not exercise sockets, CoAP-over-TCP, DTLS, or client/server state machines.
- Source sdist: `aiocoap-0.4.17.tar.gz`, SHA-256 `464c8d2b85ec1ef435dabeaa3fb6c8256b40fadfe6ce4ca83b93acb8d555f436`.
- Runtime: CPython 3.12, Atheris 3.1.0 and its hash-locked CPython 3.12 wheel; exact wheel hashes and the full source archive are included under `results/aiocoap-97-formal/`.
- Initial corpus: eight generated CoAP datagrams; the seed manifest and pre-run replay are in the formal result directory.

## Formal campaign

- Start/end UTC: `2026-11-17T12:23:20Z` / `2026-11-17T12:53:42Z`.
- Measured monotonic campaign span: 1,821.890 seconds. Atheris/libFuzzer reports 1,817 seconds for the 1,800-second `-max_total_time` run.
- Isolation: Docker `--network none`, one CPU, 4 GiB memory/swap limit; libFuzzer RSS watchdog explicitly set to 3,500 MiB.
- Exit status: fuzzer 0, corpus replay 0, artifact replay 0.
- Final libFuzzer statistics: 4,902,548 executions; 2,698 average executions/second; 620 new units; `cov=64`, `ft=323`; peak RSS 2,061 MiB; on-disk corpus replayed 121 files.
- All eight seeds passed before fuzzing. All 121 saved corpus files and all four emitted `slow-unit` artifacts replayed without exceptions or timeouts.
- This Python/Atheris profile does not build the parser with ASan/UBSan. The log's missing optional `__sanitizer_*` callback warnings are retained and are not reported as sanitizer coverage or findings.

## Slow-unit triage

The fuzzer wrote four `slow-unit-*` artifacts after observed single-input times of 10, 21, 27, and 50 seconds. Each artifact was then replayed five times in a fresh, network-isolated container with a five-second per-input timeout. All 20 replays passed; the slowest measured replay was 0.000126 seconds. The campaign therefore produced slow-unit candidates, but the parser slowdown was not reproducible during independent replay. The original artifacts, fuzzer log, replay script, and timing JSON are retained. The cause of the original latency is not established; host memory pressure was present during the run.

## Excluded attempts

- `results/aiocoap-97-interrupted-attempt-1/` stopped after the container/session disappeared before a final status and replay records were written. It is incomplete and not counted.
- `results/aiocoap-97-attempt-2-default-rss-limit/` stopped after 1,130.862 seconds because libFuzzer's default 2,048 MiB RSS watchdog fired, although the Docker memory limit was 4 GiB. Its OOM-named artifact replayed without exception. It is retained as diagnostic evidence and is not counted as the accepted campaign.
- The completed campaign raised the libFuzzer RSS watchdog to 3,500 MiB and completed the requested duration; it is the only formal result used for acceptance.

## Acceptance

Accepted as a completed aiocoap 0.4.17 CoAP datagram-parser baseline. No unexpected exception or reproducible slow input was found in post-run replay. Slow-unit artifacts and earlier incomplete attempts remain documented limitations/diagnostics. The image-cleanup record is in `image-cleanup.txt`.

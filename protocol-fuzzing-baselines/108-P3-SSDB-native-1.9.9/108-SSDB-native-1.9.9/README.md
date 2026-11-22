# #108 SSDB native protocol baseline

This package benchmarks SSDB's official `1.9.9` release tag at commit `3e556e4bf4cee96d2577e3c3002f00c540e4ba10`. The upstream [Releases page](https://github.com/ideawu/ssdb/releases) identifies 1.9.9 as Latest. The release source still embeds `1.9.8` in its internal version file, so the built server's `--help` output reports `ssdb-server 1.9.8`; the release tag, commit, source archive hash, and this runtime discrepancy are all recorded. The benchmark is identified by the verified source release tag, with the stale runtime string disclosed.

The scope is SSDB's native TCP protocol on loopback port 8888. Requests are sequences of length-prefixed blocks terminated by a blank line; values can contain LF bytes, so newline splitting alone is not a valid framing rule. Redis RESP compatibility and replication are excluded. Each testcase restarts SSDB with a fresh, dedicated LevelDB directory. AFLNet uses the custom request parser and response-state feedback; neither `bitmap_cvg` nor response-state path counts are source coverage.

The 12 deterministic seeds cover version/info, key-value set/get/delete/increment, hash, sorted-set and queue operations, an embedded-LF value, malformed length, and a truncated block. The profile, source patch stack, seed generator, seed hashes, build lock, binaries, full campaign output, reset log, replay reports, smoke checks, and diagnostic attempts are included.

## Formal result

AFLNet completed 1,800.228 mutation seconds and exited with code 0. The run recorded 2,229 executions, 12 response-state paths, 9 cycles, 100% reported stability, no variable paths, no unique crashes, and no unique hangs. The final queue contained the 12 initial entries and all 12 replayed successfully: 10 produced a response and 2 timed out while the target process remained alive. All 12 original seeds also replayed successfully. The 2,255 reset-hook events completed without failures; median reset time was 181 ms, p95 was 259 ms, and maximum was 359 ms. Before/after version, SET/GET, embedded-LF, delete/missing-key smoke tests passed and the listener closed.

## Rebuild and reproduce

Build from `profile/ssdb-benchmark/` and run the formal profile in a fresh results directory:

```sh
docker build -t codex-benchmark-108-ssdb:2026-11-18 profile/ssdb-benchmark
mkdir -p results
docker run --rm --network none -v "$PWD/results:/results" codex-benchmark-108-ssdb:2026-11-18 /opt/ssdb/run.sh /results/formal 1800
```

The successful 60-second preflight is under `evidence/preflight/pass-v4-60s/`. Earlier failed preflights and an early-aborted formal attempt remain separately labeled under `evidence/`; they are not included in the formal metrics. The exact target image IDs and inactive Docker build cache were removed after artifact validation; see `CLEANUP.txt`. Automation-framework experience is maintained only in the central `基准化经验库.md`, outside this protocol package.

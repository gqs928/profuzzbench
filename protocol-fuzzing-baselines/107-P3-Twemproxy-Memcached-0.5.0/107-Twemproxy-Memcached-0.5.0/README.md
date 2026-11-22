# #107 Twemproxy Memcached ASCII baseline

This package benchmarks the official Twitter Twemproxy `0.5.0` release, tag commit `894d78378c0720642184e5bbfcb718bb179dd7ce`, as a Memcached ASCII proxy. The proxy listens on loopback TCP/11211 and forwards to one local Memcached backend on TCP/11212. The formal container used `--network none`; Redis mode, sharding, TLS, and UDP are outside this profile.

The seed corpus has 11 deterministic Memcached ASCII command streams covering version, reads, storage, add/replace, append/prepend, counters, delete/gets, touch/GAT, stats, malformed commands, and a truncated value. Storage seeds validate their declared body length and CRLF terminator. Each testcase resets both proxy and backend, isolating process and cache state.

## Formal result

AFLNet completed the requested 1,800-second mutation window in 1,800.243 seconds, anchored at the patched state-aware-loop marker. It completed with exit code 0 after 1,309 executions, 11 response-state paths, 100% reported stability, `cycles_done=0`, no unique crashes, and no unique hangs. The target is not coverage-instrumented: the 0.00% bitmap is engine feedback, not source coverage. The low execution count reflects restarting the proxy and backend for every testcase and should be retained when comparing throughput.

All 11 initial seeds and all 11 final queue entries replayed with zero replay-tool failures. Each corrected report records the Twemproxy process alive after the request. The outcomes were 7 responses, 3 EOFs, and 1 timeout; EOF or timeout alone is not a target crash. The before/after SET, GET, INCR, and DELETE smoke checks passed, all seed hashes passed, and the listener-shutdown check confirmed closure.

The first smoke attempt also queried STATS through the proxy. Twemproxy closed that connection, so the check failed before the formal campaign started. The corrected smoke uses end-to-end data operations and passed in the fixed 60-second preflight and the formal run. The original preflight and its correction are preserved under `evidence/`.

The first post-run replay report used a hard-coded PID path that omitted the `formal/` output subdirectory. That made the `target_alive_after_send` field false for all samples even though responses were received. The corrected replay uses the exported `WORKDIR`, confirmed all 22 seed/queue samples remained alive, and replaced the primary replay reports. The original reports and a correction note are retained in `evidence/formal/replay/` and `corrections/`; the formal fuzz run was not repeated.

## Rebuild and reproduce

Build the image from `profile/twemproxy-memcached-benchmark/`:

```sh
docker build -t codex-benchmark-107-twemproxy:2026-11-18 profile/twemproxy-memcached-benchmark
mkdir -p results
docker run --rm --network none -v "$PWD/results:/results" codex-benchmark-107-twemproxy:2026-11-18 /opt/benchmark/run.sh /results/formal 1800
```

The image and builder cache were removed after the deliverable was verified; the package contains the build context, pinned source snapshots, parser patch and seed files. The automation experience for this and other protocols is maintained only in the parent directory's aggregate `基准化经验库.md`.

# #106 Dragonfly Memcached ASCII baseline acceptance

## Required evidence

- Verify the Dragonfly v2.1 source commit, recursive Helio revision, reused target binary SHA-256, build lock, and runtime dependencies.
- Regenerate and verify the deterministic Memcached ASCII seeds; well-formed storage frames must match their declared byte lengths.
- Replay every initial seed through the instrumented adapter; distinguish reproducible target ASan crashes from replay/infrastructure failures. Pass live Memcached `VERSION` and `STATS` smoke checks using the same verified binary before fuzzing.
- Complete one 1,800-second AFL++ campaign and confirm `run_time` and the exit status.
- Replay every final queue and crash input in a fresh target process; report all counts and failures.
- Pass post-campaign smoke, ZIP CRC and SHA-256 checks, update the matrix and central experience library, and remove the exact temporary Docker image and containers.

## Interpretation

The profile uses upstream Dragonfly's AFL++ adapter and native edge feedback. A new target process per testcase resets in-memory cache state. Dragonfly requires a nonzero TCP listener to enable its Memcached listener; both TCP listeners are bound to loopback inside a Docker network-isolated container, and only `--memcached_port` receives fuzz input. The preflight observed reproducible ASan reports on several valid Memcached data seeds; these are treated as target outcomes and replayed in the crash evidence. The benchmark does not claim coverage of the binary protocol, UDP, TLS, persistence, cluster mode, or concurrent clients.


## Recorded outcome

The 1,800-second run completed with exit code 0 (26,016 executions, 314 queue entries, 17.38% stability, 14 crashes, no hangs, and `cycles_done=0`). Queue replay was 314/314 with 52 reproducible ASan reports; crash replay was 14/14 with all 14 reproducing; pre-seed replay was 11/11 with 7 reproducing. Replay-tool failures were 0. The sanitizer signature is a heap-buffer-overflow write symbolized to `mi_free`, called by `dfly::(anonymous namespace)::MGetGeneric`. VERSION/STATS smoke passed before and after fuzzing. This baseline records a reproducible instrumented-build finding and remains exploratory because of low stability and no completed AFL++ cycle.

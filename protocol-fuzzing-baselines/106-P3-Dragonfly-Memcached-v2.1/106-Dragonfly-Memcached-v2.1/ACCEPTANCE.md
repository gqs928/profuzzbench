# #106 Dragonfly Memcached ASCII baseline acceptance

## Required evidence

- Verify the Dragonfly v2.1 source commit, recursive Helio revision, reused target binary SHA-256, build lock, and runtime dependencies.
- Regenerate and verify the deterministic Memcached ASCII seeds; well-formed storage frames must match their declared byte lengths.
- Replay every initial seed through the instrumented adapter; distinguish reproducible target ASan crashes from replay/infrastructure failures. Pass live Memcached `VERSION` and `STATS` smoke checks using the same verified binary before fuzzing.
- Complete one 1,800-second AFL++ campaign and confirm `run_time` and the exit status.
- Replay every final queue and crash input in a fresh target process; report all counts and failures.
- Pass post-campaign smoke, ZIP CRC and SHA-256 checks, update the matrix and central experience library, and remove the exact temporary Docker image and containers.

## Recorded result

The formal 1,800-second campaign completed (AFL++ exit code 0; `run_time=1800`, 26,016 executions, 314 queue entries, stability 17.38%, 14 saved crashes, 0 hangs, `cycles_done=0`). All queue entries (314/314), saved crashes (14/14), and initial seeds (11/11) were replayed with 0 replay-tool failures. ASan diagnostics reproduced for 52 queue entries, all 14 formal crash inputs, and 7 initial seeds. The stack is symbolized to a heap-buffer-overflow write in `mi_free`, called from `dfly::(anonymous namespace)::MGetGeneric`. VERSION/STATS smoke passed before and after the campaign. Keep reproduced target findings distinct from replay infrastructure failures; do not label the target as crash-free. Treat this as exploratory due to low stability and no completed AFL++ cycle. The `formal/` directory is a self-contained Docker build context; after packaging, the task image and its disposable build cache were removed.

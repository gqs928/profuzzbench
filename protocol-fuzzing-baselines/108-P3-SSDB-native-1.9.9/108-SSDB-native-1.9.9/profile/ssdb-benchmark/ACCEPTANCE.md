# #108 SSDB native protocol baseline acceptance

## Required evidence

- Verify SSDB's upstream 1.9.9 release tag, exact source commit and source archive hash. Record the upstream's stale 1.9.8 runtime string from `src/version.h`/`version` and the `--help` output; do not confuse it with the selected release tag.
- Build AFLNet with the SSDB parser; run the parser unit test (including empty/blank inputs) and validate deterministic seed hashes.
- Pass the real-server version, set/get (including an embedded-LF value), delete and missing-key smoke checks.
- Complete a 1,800-second response-state campaign and retain mutation duration, shutdown duration, fuzzer exit code and reset hook latencies.
- Replay every queue/crash sample with a fresh database directory, then repeat smoke and listener shutdown checks.
- Verify package CRC and SHA-256, update the matrix and central experience library, and remove only this campaign's target image and containers.

## Interpretation and limits

SSDB persists data to LevelDB, so this profile resets by stopping the process and deleting only the dedicated benchmark data directory before restart. Response-state paths are black-box protocol feedback, not SSDB source coverage. It covers the native SSDB TCP protocol, not Redis RESP compatibility mode or replication.

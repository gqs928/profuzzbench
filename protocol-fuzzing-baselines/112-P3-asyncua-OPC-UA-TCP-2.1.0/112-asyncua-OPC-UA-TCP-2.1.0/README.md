# asyncua 2.1.0 — OPC UA/TCP baseline

This profile targets the upstream `FreeOpcUa/opcua-asyncio` release tag `v2.1.0`, peeled commit `a5a3ce0f6c012e8b09d3e9a948e25a64b2e29b37`. It runs the upstream asyncua server with a deterministic writable variable and tests OPC UA Binary over TCP using `SecurityPolicy None`. The profile excludes encrypted SecureChannels, HTTPS, PubSub and UDP discovery. The target is not instrumented; AFLNet reports black-box protocol response states, not source coverage.

## Seeds and feedback

The 38 deterministic streams include HEL and OPN handshake messages, 32 HEL+OPN-prefixed service-request fixtures, one HEL+OPN+CloseSecureChannel fixture and three explicit UACP parser fixtures from the upstream open62541 corpus. The source corpus files carry a four-byte memory-limit trailer for the open62541 OSS-Fuzz harness; `make-seeds.py` strips it only when the UACP frame length proves the trailer is external. Since the upstream secure-message fixtures use ChannelId/TokenId 1, the generator retargets MSG/CLO headers to asyncua 2.1.0's first channel and token (ChannelId 6, TokenId 13), verified against the pinned server source. `SEED-INDEX.tsv` identifies each input as a live seed, stateful fixture or parser fixture and records its origin and hash. The preflight replays every seed against a fresh asyncua process; a replay infrastructure failure blocks the formal campaign.

AFLNet splits UACP messages by the little-endian message-size field, preserves malformed tails for mutation, and derives response states from ACK/ERR/OPN/CLO or the numeric service response NodeId in MSG. This is black-box protocol feedback. The seed fixtures originate from another implementation, so their successful behavior must be established by the recorded replay rather than assumed from their source.

## Build and run

```sh
docker build --pull=false -t codex-asyncua-2.1.0:2026-11-20 .
mkdir -p results
docker run --rm --network none --user "$(id -u):$(id -g)" \
  -v "$PWD/results:/results" \
  codex-asyncua-2.1.0:2026-11-20 /opt/asyncua-bench/run.sh /results/formal 1800
```

The formal run requests 1,800 measured mutation seconds. It saves the fuzzer log and stats, timer-control record, seed source and generated corpus, pre/post seed checks, reset latency, per-seed and final queue replay reports, server logs, protocol smoke results, source locks, runtime Python/OS package versions and container identity. The centralized framework lessons belong in the top-level `基准化经验库.md`, not this protocol package.

## Completed formal run

The release page marked `v2.1.0` as the latest asyncua release when this profile was selected. The profile is pinned to commit `a5a3ce0f6c012e8b09d3e9a948e25a64b2e29b37`. The successful 60-second preflight is `results/preflight-60s-r4`; earlier failed setup attempts are kept separately and are not counted as formal runs.

The formal run started at `2026-11-20T16:56:38Z` and ended at `2026-11-20T17:32:03Z`. AFLNet's `AFLNET_MUTATION_START` timer recorded 1,800.007 seconds of mutation in 2,127.983 seconds overall wall time; the wrapper sent one stop signal and AFLNet exited 0. The final stats report 718 executions, 38 response-state paths, 2 cycles, 100% stability, 0 unique crash and 0 unique hang. The target restarted successfully 796 times (median 1,500 ms, p95 1,833 ms, maximum 2,812 ms), which explains the low execution rate.

All 38 initial seeds and 38 final queue samples were replayed with zero infrastructure failures, target exits or sanitizer findings. Each replay set produced 36 responses and 2 EOFs from the two parser-negative fixtures; both target processes remained alive, so those EOFs are not classified as crashes or hangs. The before/after OPC UA smoke tests passed HEL/ACK, OpenSecureChannel, GetEndpoints and a client session read/write. The listener was closed after the run. Image identity and Docker version are recorded under `results/formal/`; the task-specific image is removed after preserving this evidence.

Preflight history records three corrected setup issues: result-volume ownership, cross-implementation channel/token IDs, and a hard-coded namespace/NodeId in the smoke client. The final r4 preflight passed all gates. These findings are consolidated only in the central framework experience library.

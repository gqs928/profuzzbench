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

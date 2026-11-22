# node-opcua 2.187.3 — OPC UA/TCP baseline

This profile targets the official `node-opcua/node-opcua` `v2.187.3` release (peeled Git commit `126ee937fe6d49403b6a5a8b84e01d5869be91ab`). The benchmark server and client use the published `node-opcua@2.187.3` package with a committed npm lockfile. The endpoint is loopback-only and exposes OPC UA Binary over TCP with SecurityPolicy None. The target is not source-instrumented; AFLNet's response-state feedback is not source coverage.

## Seeds and feedback

The 38 deterministic streams derive from the existing upstream open62541 wire corpus. The OSS-Fuzz harness appends a four-byte memory-limit trailer; the generator removes it only when the declared UACP frame length proves it is external. Thirty-two HEL+OPN-prefixed service requests cover the service fixture set, plus HEL, HEL+OPN, CloseSecureChannel and three explicit parser negatives. A raw handshake against the pinned benchmark server returned `ChannelId=2`; the MSG/CLO fixtures therefore carry `ChannelId=2` and `TokenId=1`. SecureChannel sequence numbers are also target-specific: OPN is sequence 1 and the first MSG/CLO is sequence 2. The source corpus carried later sequence values and ChannelId=1, so the generator rewrites only those state fields while preserving request IDs and payloads. The index labels valid handshake seeds, stateful requests and parser fixtures separately. Preflight follows AFLNet's actual exchange model: split by UACP frame, send one frame, collect its response, then send the next frame. It checks ACK/OPN/MSG response sequences and rejects ERR responses; this matters because the server may reject a coalesced HEL+OPN+MSG write before its asynchronous SecureChannel state is ready.

The AFLNet adapter parses UACP frame lengths and derives response states from ACK/ERR/OPN/CLO or MSG service response IDs. This is black-box protocol feedback. The seed corpus is from a different implementation, so live compatibility is established by a per-input replay gate rather than assumed.

## Verified result

The official release page marked v2.187.3 as latest when checked on 2026-11-20. The formal AFLNet campaign completed its requested 1,800 mutation seconds in 1,800.179 seconds (2,053.567 seconds overall wall time), with exit code 0: 1,144 executions, 38 response-state paths, 4 cycles, 100% stability, 0 crashes and 0 hangs. The 0% bitmap is expected for this black-box feedback profile and is not source coverage. All 38 initial seeds and all 38 final queue entries replayed; each set had 35 response events and 3 EOF events, with 0 infrastructure failures, 0 sanitizer findings and 0 target exits. The EOFs were the CloseSecureChannel fixture, which closes after ACK/OPN, and two malformed-input fixtures; the target remained alive. Pre/post HEL-ACK, OpenSecureChannel, GetEndpoints and real client session read/write (42→43) smoke tests passed, and the listener was closed. The formal output and the successful 60-second check are under `results/formal/` and `results/preflight-60s/`.

## Build and run

```sh
docker build --pull=false -t codex-node-opcua-2.187.3:2026-11-20 .
mkdir -p results
docker run --rm --network none --user "$(id -u):$(id -g)" \
  -v "$PWD/results:/results" \
  codex-node-opcua-2.187.3:2026-11-20 /opt/node-opcua-bench/run.sh /results/formal 1800
```

The formal campaign requests 1,800 measured mutation seconds. Results include source and npm dependency locks, generated seeds and hashes, timer control, fuzzer stats, reset latency, pre/final queue replay, server logs, real protocol smoke tests and listener shutdown. Framework experience is recorded only in the centralized top-level `基准化经验库.md`; this protocol package does not contain an experience entry.

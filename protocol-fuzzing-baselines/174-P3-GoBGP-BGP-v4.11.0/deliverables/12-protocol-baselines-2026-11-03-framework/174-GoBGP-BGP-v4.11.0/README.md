# GoBGP v4.11.0 BGP parser baseline

This profile exercises upstream `pkg/packet/bgp.ParseBGPMessage` through Go's native fuzz engine. The test adapter adds OPEN, UPDATE, KEEPALIVE, and NOTIFICATION seeds without changing upstream production code. The scope excludes peer FSM, routing policy, and network transport.

Run `build.sh`, `run-formal.sh`, `run-replay.sh`, and `run-smoke.sh` from this directory. The build script extracts the locked Go 1.25.5 archive into `tools/go` when needed. Source and toolchain hashes are in `source-lock.json`; formal results and replay corpus are recorded in `ACCEPTANCE.md`.

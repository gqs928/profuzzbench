# GoBGP BGP v4.11.0 acceptance

## Locked target

- Upstream tag `v4.11.0`, commit `53ceb78fe284018ce83a92f3039198f0a86dc823`; source archive SHA-256 is recorded in `source-lock.json`.
- Target is upstream `pkg/packet/bgp.ParseBGPMessage`, exercised by `FuzzBaselineParseBGPMessage` with Go's native fuzz engine. The adapter adds OPEN, UPDATE, KEEPALIVE, and NOTIFICATION seeds without changing production code.
- Scope excludes the peer FSM, routing policy, and network transport.

## Build and runtime

- Go 1.25.5 for linux/amd64; the toolchain archive hash is locked in `source-lock.json`.
- The profile build script extracts the locked toolchain when `tools/go/bin/go` is absent, then compiles and checks the target package.

## Results

- Formal run: 1,801.035 seconds, exit 0, 68,377,233 executions, 437 new interesting inputs, 459 total corpus entries; no crash or hang.
- Frozen corpus: 455 generated inputs are preserved under `source/gobgp-4.11.0/pkg/packet/bgp/testdata/fuzz/FuzzBaselineParseBGPMessage/`, alongside four source seeds.
- Full corpus replay: exit 0; all 459 corpus entries passed.
- Smoke: 100 additional fuzz executions after gathering the 459-entry baseline; exit 0, no crash or hang.

## Evidence

Build, formal, replay, and smoke logs are under `results/`. The independent delivery archive contains the locked upstream source, toolchain archive, frozen corpus, harness, scripts, and this acceptance record.

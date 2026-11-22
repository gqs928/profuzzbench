# #103 KeyDB Redis/RESP baseline

Target: Snap Inc. KeyDB v6.3.4, the official latest release checked on 2026-11-18, built from source commit `7e7e5e57d25fe246a8201f0acf5e7363c0bf1e14`. The test scope is plaintext RESP2/RESP3 over loopback TCP/6379.

The formal AFLNet run used black-box Redis response-state feedback (`-n -E`), not KeyDB source coverage. Its patched mutation-loop timer measured 1,800.085 seconds. The run produced 709 executions, 60 paths, zero crashes, and 29 hang candidates. All 170 queue items were independently replayed with a six-second response timeout; all 29 hang candidates were also replayed against fresh KeyDB processes. The acceptance record distinguishes no-response candidates from process crashes.

Seeds are deterministic RESP command sequences rather than packet captures. The profile, exact formal runtime snapshot, build and runtime locks, campaign outputs, replay records, smoke results, and checksums are included in the protocol delivery ZIP. Framework lessons are maintained only in the aggregate `基准化经验库.md`, outside this protocol package.

Official sources: [KeyDB v6.3.4 release](https://github.com/Snapchat/KeyDB/releases/tag/v6.3.4) and [v6.3.4 build instructions](https://github.com/Snapchat/KeyDB/blob/v6.3.4/README.md#building-keydb).

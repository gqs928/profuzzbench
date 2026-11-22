# #104 Valkey Redis/RESP baseline

Target: Valkey 9.1.3, the official latest stable release checked on 2026-11-18, built from source commit `29173b67508b2de4c0f0ed551f3b47cf19fc3ca8`. The protocol scope is plaintext RESP2/RESP3 over loopback TCP/6379.

The formal AFLNet campaign measured 1,800.160 seconds from its patched mutation-loop marker. It recorded 587 executions, 45 response-state paths, zero crashes, and 60 hang candidates. All 125 queue samples were replayed with a six-second response timeout; all 60 hang candidates were also replayed against fresh Valkey processes. The acceptance record distinguishes no-response candidates from process crashes and notes that this profile provides no source coverage.

The 17 deterministic seeds are generated RESP command sequences, not packet captures. The independent ZIP includes the profile, source and build/runtime locks, preflight and formal evidence, queue and hang replays, smoke transcripts, and checksums. Framework lessons remain only in the aggregate `基准化经验库.md`, outside this protocol package.

Official sources: [Valkey 9.1.3 release](https://github.com/valkey-io/valkey/releases/tag/9.1.3) and [Valkey v9.1.3 build instructions](https://github.com/valkey-io/valkey/blob/9.1.3/README.md#building-valkey).

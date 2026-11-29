# BIRD BGP 2.17.1 acceptance

## Locked target

- Upstream tag `v2.17.1`, commit `7ef70b27ef907bba7479989a5376842c893b12bb`; the tag and source archive hashes are recorded in `source-lock.json`.
- Target is the BIRD BGP-4 peer on loopback TCP/179. AFLNet uses a BGP framing adapter and black-box server-response state feedback. BIRD is not instrumented, so this profile makes no source-code coverage claim.
- Each test resets the daemon before connecting. The scope excludes external routing policy, real network peers, and route propagation beyond the configured peer.

## Results

- Formal campaign ran for 1,800 seconds and ended with the expected `timeout` status 124. It completed 2,218 executions, recorded 3 replayable new response-state paths, 0 crashes, 0 hangs, and 12 MiB peak RSS. The AFL bitmap coverage is 0 because the target runs in dumb mode; the response-state paths are the applicable feedback signal.
- The final queue contains the 6 original BGP seeds. All 6 final queue inputs replayed successfully, with per-input BIRD reset and response traces saved under `results/replay-final-20261128/`.
- Seed smoke opened 6 fresh connections; all 6 received the 53-byte BIRD OPEN greeting and a response to the submitted seed. Results are saved under `results/smoke-final-20261128/`.
- Formal output and the earlier diagnostic run are retained under `results/`; the accepted final run has no `waitpid` cleanup warning.

## Evidence

The independent ZIP includes the locked upstream source, AFLNet adapter/build inputs, seeds, run scripts, formal log and statistics, replay evidence, smoke evidence, and this acceptance record. Rebuild and run instructions are in `README.md`.

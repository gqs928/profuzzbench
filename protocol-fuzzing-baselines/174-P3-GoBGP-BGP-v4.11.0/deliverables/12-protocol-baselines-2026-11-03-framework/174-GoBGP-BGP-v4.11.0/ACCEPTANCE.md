# 174 GoBGP BGP direct-drive acceptance

## Scope

The target is GoBGP v4.11.0 (`53ceb78fe284018ce83a92f3039198f0a86dc823`) as a native loopback BGP service on TCP/179. AFLNet sends mutated BGP messages to the production peer receive path. Its dumb-mode feedback records response states; it is not source-code coverage. GoBGP and AFLNet are not sanitizer-instrumented in this profile.

The command-line `SEED` argument is recorded as run metadata only: AFLNet 2.56b has no RNG-seed option. In AFLNet, `-q` selects a response-state algorithm and `-s` selects a seed-selection algorithm. The direct-drive entry uses valid round-robin selectors (`-q 2 -s 2`) with state-aware mode enabled. Earlier attempts incorrectly passed the target seed as `-s`, which is an enum selector and caused the state/seed-selection loop to stall.

## Short check and formal run (2026-12-10)

- The corrected 30-second short check completed with wrapper exit 0 and engine exit 124 from the configured timer: 119 executions, 6 response states, no new state, and no AFL crash/hang artifacts. Each input reset the service. Evidence: `results/direct-drive-state-aware-short-30s-20261210/`.
- The peer-FSM formal campaign ran from `2026-12-10T11:53:19Z` to `2026-12-10T12:23:20Z` (1,801 engine seconds). It completed 6,626 executions over 32 queue cycles; AFLNet retained 6 response states, found no additional state, and reported zero unique crashes and hangs. Peak RSS was 12 MiB; slowest execution was 1,000 ms. Engine exit was 124 from the 1,800-second timer and the wrapper exit was 0. This profile has no instrumented code-coverage metric; do not interpret six response states as source coverage.
- A loopback packet capture taken during the formal run recorded 57,367 packets with zero capture drops, 6,660 TCP streams, 6,229 client-to-service payload frames / 464,671 bytes, and 10,468 service-to-client payload frames / 457,538 bytes. Wireshark decoded BGP messages in both directions, including server-side OPEN, NOTIFICATION, and KEEPALIVE messages. Capture summary and raw `.pcapng` are beside the run logs.
- A fresh GoBGP process replayed all 6 final AFLNet queue inputs. Each was delivered over TCP/179 and received a complete 63-byte BGP OPEN response; all six target start/stop cycles exited 0. Results: `final-queue-replay.json`.

The formal run validates sustained direct interaction with the GoBGP peer receive path and clean timed shutdown. AFLNet did not discover a new response state beyond the six states in the initial seed queue; retain this limitation in comparisons. No sanitizer result is claimed.

## Earlier diagnostics

Earlier runs on 2026-12-09 stalled at 48 executions / 6 response states and were killed with exit 137. Their logs remain under the `direct-drive-*-20261209/` result directories as diagnostic history. The prior 1,801-second Go fuzz run (68,377,233 executions) covers `ParseBGPMessage` in-process only; it is separate parser evidence and does not substitute for the peer-FSM network campaign.

## Rebuild and run

```sh
./build.sh
./build-aflnet.sh
./run.sh OUTDIR DURATION_SECONDS SEED
```

The build requires Go 1.25+, make, gcc, patch, Python 3, and a free TCP/179 port. `build-aflnet.sh` installs the patched executable at `tools/afl-fuzz`, the exact binary used by `run.sh`. `run.sh` starts and stops GoBGP, records `SEED` as metadata, and stores run output under OUTDIR. `AFLNET_STATE_AWARE=0` disables response-state selection; optional `AFLNET_STATE_ALGO` and `AFLNET_SEED_ALGO` values configure valid AFLNet selector enums when state-aware mode is enabled.

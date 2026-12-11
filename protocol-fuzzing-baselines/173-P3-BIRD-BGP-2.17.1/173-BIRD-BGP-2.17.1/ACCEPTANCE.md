# Acceptance: BIRD 2.17.1 BGP peer (173)

## Target and scope

This package builds the pinned BIRD 2.17.1 daemon and drives its real BGP peer implementation over loopback TCP/179 using AFLNet response-state feedback. The passive local peer accepts a BGP OPEN with matching remote AS and an IPv4 unicast channel, followed by KEEPALIVE. The daemon is restarted between AFLNet cases. BIRD is not instrumented: there is no source-coverage claim. Route policy, route propagation, and production routing are outside scope.

## Direct protocol smoke (2026-12-09)

The packaged daemon completed a direct BGP exchange: the client sent OPEN, BIRD returned OPEN (47 bytes), the client sent KEEPALIVE, and BIRD returned KEEPALIVE (19 bytes). The check is in `results/protocol-smoke-20261208/peer-smoke.log`; it calls the target daemon over TCP and verifies message types and lengths.

## Recovered entry checks (2026-12-09; historical)

The original 3-second entry command exited 0 and recorded 7 executions, including six corpus dry runs. Its `SEED` argument was incorrectly forwarded to AFLNet's `-s`, which selects a seed algorithm rather than an RNG seed; this run is retained as historical startup evidence only. The corrected entry records `SEED` as metadata and uses validated algorithm selectors.

The historical 30-second follow-up reached 48 executions and 6 paths, then required SIGKILL (engine exit 137; wrapper failed). It remains a failed entry check, not a target crash. Its shutdown defect is superseded by the corrected timed-stop checks below.

## Historical formal summary (not used as the current acceptance run)

The surviving batch and experience-library summary reports an earlier 1,800-second AFLNet campaign with 2,218 executions, 3 replayable response-state paths, 6 final corpus entries, 6/6 replay, and no reported crashes or hangs. Its raw log and frozen queue were unavailable, so this summary is retained as historical context; the current acceptance is based on the independently recorded run below.

## Corrected entry and packet proof (2026-12-10)

`run.sh` now records the caller's `SEED` as metadata and uses valid AFLNet selectors (`-q 3 -s 2` by default). The timer signals only AFLNet; its handler stops the current child and the wrapper then stops BIRD. A 30-second check completed with timeout status 124 and wrapper status 0, 59 executions, 6 response states, 0 crashes/hangs, and 12 MiB peak RSS. AFLNet printed `error waitpid` while handling the timed SIGINT; no SIGKILL escalation occurred and the wrapper cleaned up. This signal-time diagnostic is retained in the raw log.

A separate 5-second check ran 11 executions. Its loopback capture contains 128 packets / 9,673 bytes with zero drops; Wireshark decoded client OPEN messages and BIRD OPEN/NOTIFICATION replies (types 1 and 3) over TCP/179. The capture is `results/direct-entry-short-5s-packet-capture-20261210.pcap`, beside the short-run fuzzer statistics and log.

## Direct-drive formal run (2026-12-10)

The corrected entry ran from `2026-12-10T13:07:59Z` through `2026-12-10T13:38:00Z` (1,801 seconds). It completed 3,790 executions over 13 cycles, with 6 response states, AFL bitmap coverage 0.00% (dumb mode), 0 unique crashes, 0 unique hangs, a 1,000 ms slowest execution, and 12 MiB peak RSS. Timeout status was 124 at the requested duration and the wrapper exited 0. The timed SIGINT produced the same `error waitpid` diagnostic noted above; no SIGKILL escalation, crash artifact, or hang artifact was recorded. BIRD is uninstrumented; these are AFLNet response-state observations, not source-coverage results.

The final corpus replay deduplicated queue and replayable-state samples to 6 unique inputs. Each input was delivered over loopback TCP/179 to a fresh BIRD process; 6/6 connections sent all bytes and received a 68-byte BGP reply containing OPEN and NOTIFICATION messages. Per-sample hashes, bytes, reply types, and server start/stop statuses are in `results/direct-entry-final-replay-20261210/final-queue-replay.json`.

## Provenance and reproduction

The indexed numbered archive was missing, so this package was reconstructed from the BIRD 2.17.1 source archive retained with target 180, the surviving 173 entry overlay, local AFLNet source/binaries, and adjacent BGP records. The original historical formal log/queue remain unavailable; the new 2026-12-10 formal log, corpus, and replay evidence are included here. Source and tool hashes are recorded in `source-lock.json` and `tool-lock.json`. Run `./build.sh` and `./build-aflnet.sh`, then `./run.sh OUTDIR DURATION_SECONDS SEED`. Build prerequisites: autoconf, automake, bison, flex, GCC, make, and readline development headers. The input directory contains six BGP `.bin` messages; manifests are outside the fuzzer corpus.

# 173 package recovery note

The indexed 173 ZIP was absent from the extracted framework folder and the supplied outer archive. The outer archive retained only `support/run-entry-additions/173-BIRD-BGP-2.17.1` and its 2026-12-05 entry-check evidence. This numbered package was reconstructed from the BIRD 2.17.1 source archive retained with target 180, AFLNet source and patched binary, the 173 entry overlay and surviving history, BGP seeds from adjacent OpenBGPD work, and batch/experience records. The original formal log and frozen queue were not recovered.

`source-lock.json` and `tool-lock.json` record source and tool hashes. AFLNet's packaged source patch adds BGP message framing/state extraction, fixes dumb-mode child cleanup, and replaces the Graphviz link with the bundled headless stub; `build-aflnet.sh` rebuilds the included AFLNet binaries without distro Graphviz development headers. BIRD builds from the pinned archive with version `2.17.1`; `build-build.log` records successful completion. A prior initial build exposed the upstream Makefile's empty version when invoking `make` directly; the reproducible `build.sh` supplies `VERSION=2.17.1`.

Direct BGP OPEN/KEEPALIVE exchange passed against the built target. The fresh 3-second unified entry exited cleanly; a 30-second follow-up reached 48 executions but hung during timed shutdown and was killed (exit 137). That failure is retained in the acceptance summary, with no assertion that the 30-second check passed.

## 2026-12-10 correction and completion

The recovered entry incorrectly passed the user's numeric `SEED` to AFLNet `-s`, which selects a seed-selection algorithm. The corrected entry records `SEED` as metadata and defaults to valid `-q 3 -s 2` selectors. Its timeout now signals only AFLNet, allowing its handler and wrapper to stop the current child and BIRD service without SIGKILL escalation.

Corrected 30-second check: 59 executions, 6 response states, 0 crash/hang, timeout status 124, wrapper status 0, peak RSS 12 MiB. The raw log retains AFLNet's `error waitpid` message during timed SIGINT shutdown. A separate 5-second short check captured real BGP over loopback TCP/179: 128 packets, 9,673 bytes, no drops; tshark decoded client OPEN requests and BIRD OPEN/NOTIFICATION replies.

The replacement formal campaign ran 1,801 seconds (2026-12-10T13:07:59Z–13:38:00Z), with 3,790 executions, 13 cycles, 6 response states, zero unique crashes/hangs, slowest execution 1,000 ms, and peak RSS 12 MiB. AFLNet remains uninstrumented/dumb-mode; bitmap coverage is 0 and is not source coverage. The new run's full log and corpus are packaged, replacing the unavailable historical formal artifacts for current acceptance. Six unique final corpus samples were each sent to a fresh BIRD process; all six produced a 68-byte OPEN+NOTIFICATION reply.

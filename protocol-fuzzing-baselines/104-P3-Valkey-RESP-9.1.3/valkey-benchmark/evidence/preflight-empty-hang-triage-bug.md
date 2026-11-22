# Retained failed preflight

The first 30-second Valkey preflight completed its mutation interval (30.035 s), and AFLNet exited with code 0. It replayed 44 samples (77 requests and 68 replies), but the wrapper returned 24 because the hang-triage helper treated an empty candidate set as an error even though there were zero session errors. That attempt did not reach post-smoke or post-seed verification, so it is retained as a failed diagnostic run and is not counted as an accepted preflight.

The helper was corrected so an empty candidate set succeeds when `session_errors` is zero. Both the empty-candidate path and the complete 30-second preflight were then exercised successfully with the rebuilt image. The accepted run is recorded separately in `evidence/valkey-104/valkey-104-preflight/`.

# BIRD 2.17.1 BGP peer baseline

This profile exercises BIRD's BGP-4 TCP peer on port 179 with AFLNet response-state feedback. `fuzz/bgp_aflnet.inc` parses BGP message framing and maps server responses into states. The harness does not instrument BIRD, so it reports protocol response states and makes no source-code coverage claim.

Install the Graphviz development package (`libgraphviz-dev`) and a C compiler to rebuild AFLNet with `build.sh`. Then use `run-formal.sh`, `run-replay.sh`, and `run-smoke.sh` from this directory. The source archive and upstream tag resolution are recorded in `source-lock.json`.

The formal run resets the BIRD daemon for each test case so each connection starts from a fresh peer state. Scope is BGP message exchange on the configured loopback peer; routing policy and external network operation are excluded.

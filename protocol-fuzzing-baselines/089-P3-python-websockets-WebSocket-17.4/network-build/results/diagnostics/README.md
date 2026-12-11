# Python websockets direct-drive excluded attempts

- `direct-network-smoke-2026-12-05`: server startup initially failed because `serve()` was constructed outside a running asyncio loop. The harness was corrected to await `serve()` inside `run_until_complete()`.
- `direct-network-smoke2-2026-12-05`: Atheris completed 113 executions with exit 0, but its libFuzzer exit path did not run the Python `atexit` stats hook, so the required protocol callback counters were absent. The harness now emits stats from the live server loop.
- `formal-16k-cap-interrupted-2026-12-05`: stopped with exit 130 after discovering that the test server's 16 KiB maximum diverged from the original `Frame.parse(max_size=1 MiB)` profile. This run is not accepted as formal evidence. The replacement run uses a 1 MiB server limit.
- `direct-network-smoke-1m-cap-2026-12-06`: current 1 MiB configuration short test passed; the matching 30-minute run is stored separately in `direct-network-formal-30m-2026-12-06`.

These diagnostics are preserved to explain excluded runs and are not counted as acceptance results.
- `formal-1m-cap-tcp-reset-interrupted-2026-12-06`: the 1 MiB configuration was correct, but the client closed TCP immediately after sending frames. This produced repeated asyncio `socket.send() raised exception` teardown warnings. The harness now performs a masked WebSocket close handshake; a 6-second short test passed with zero such warnings. This interrupted formal run is excluded, and a matching 30-minute run is kept separately.

# Excluded early #91 run and reproducible timeout

This directory is a diagnostic attempt, not an accepted baseline. The 30-minute campaign did not complete: the in-process Atheris/libFuzzer run ended after 104 seconds with exit code 70; Docker reports `oom=false`. It executed 264,526 units and saved `artifacts/timeout-ffa0fe94ff4eba8fc158108bfd67d528fbeca3ba` (48 bytes; SHA-256 `e637ae5c434172bc7594a76f5b5759a6846642682ac0753b4bea3a4af2f8995b`).

The log stack points into telnetlib3 5.0.2's MSDP subnegotiation path: `stream_writer._handle_sb_msdp` -> `mud.msdp_decode` -> `mud.parse` -> `mud.parse_value` -> `mud._parse_table`. The exact saved input was replayed with ordinary in-process mode at `-timeout=3 -runs=1`; it deterministically exited 70 with another timeout. This is a target-parser timeout candidate, not an OOM or container failure.

A short end-to-end run using the packaged runner's fork mode completed with exit 0, merge exit 0, and post-smoke exit 0. The runner uses `-fork=1 -ignore_timeouts=1` so a timeout can be isolated while the campaign continues; crash and OOM ignoring remain disabled. Its child process must receive both the venv site-packages and the target source in `PYTHONPATH`. The final formal rerun is recorded in the sibling `telnetlib3-91-formal-fork/` directory and is evaluated separately.

The first fork probe used an incomplete child import path and is retained under `diagnostics/fork-timeout-probe/`. Later probes verified the child environment and the ordinary-mode repro. Short preflights under `telnetlib3-91-fork-preflight/` and `telnetlib3-91-fork-preflight-rebuilt/` are smoke tests, not formal campaigns.

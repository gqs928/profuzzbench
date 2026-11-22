# telnetlib3 Telnet 5.0.2 baseline acceptance

## Target and scope

- Version: telnetlib3 5.0.2, installed from the pinned PyPI source archive (`source/SOURCE-SHA256SUMS`). The runtime is CPython 3.12.3 with Atheris 3.1.0 and wcwidth 0.6.0.
- Target: the real `telnetlib3.server.TelnetServer` fed Telnet byte streams through an in-memory asyncio transport. No TCP listener, shell, or application callback is included.
- The nine seed files cover Telnet option negotiation, terminal type, environment, charset/compression subnegotiation, escaped IAC data, and truncated control sequences. All nine passed the preflight and post-run seed checks.
- Build inputs, interpreter and target paths, and hashes are recorded in `build-lock.txt`.

## Accepted formal run

The campaign used Atheris/libFuzzer fork mode for the configured 1,800-second run. The wrapper recorded 1,873 seconds wall time; libFuzzer reported 1,871 seconds and exited 0. Merge and the 1,000-run post-smoke both exited 0. The seed preflight and post-run smoke each passed.

Final libFuzzer counters were 3,326,011 executions, `cov=2024`, `ft=6935`, and 1,847 corpus entries. These are libFuzzer feedback counters, not source-line coverage. The run saved 37 timeout artifacts and no crash or OOM artifacts (`oom/timeout/crash=0/37/0`). The runner ignores only per-input timeouts in fork mode; `ignore_ooms=0` and `ignore_crashes=0` remain explicit in `fuzz-settings.txt`.

All 37 saved timeout artifacts were replayed one at a time using ordinary in-process Atheris with the same 10-second per-input timeout. All 37 reproduced as libFuzzer timeouts (each approximately 13.3 seconds including process startup); each stack ends in `telnetlib3.server.TelnetServer.data_received`. These are 37 saved triggering inputs, not a claim of 37 distinct defects. The JSON retains the SHA-256 and exit output for every testcase at `replay/timeout-artifact-replay.json`. The earlier 48-byte MSDP table-parser timeout was also reproduced independently in the excluded diagnostic run under `results/telnetlib3-91-formal/`.

The merged corpus was separately replayed against `TelnetServer.TestOneInput`: all 955 inputs passed, with no target exception or replay timeout (`replay/merged-corpus-replay.json`). The campaign's timeout inputs remain preserved as findings; fork mode allowed the full-duration campaign to finish without suppressing crashes or OOMs.

## Excluded diagnostic run

An earlier in-process 30-minute attempt stopped after 104 seconds on a reproducible timeout and is not included in the accepted counters. Its log, artifact, and reproduction details remain in `results/telnetlib3-91-formal/`. Short fork-mode preflights are also preserved there and are not formal runs.

## Docker cleanup

The dedicated completed-run container and profile image were removed after the accepted result was verified. Exact IDs and reclaimed-space checks are in `docker-cleanup.txt`; shared base images were retained.

This protocol package contains no per-protocol experience entry. Reusable automation-framework lessons belong only in the central `基准化经验库.md`.

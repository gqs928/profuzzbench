# Acceptance: hostapd 2.11 RADIUS response parser

## Locked implementation and scope

- Official hostapd 2.11 source archive; SHA-256 is recorded in `source-lock.json`. The complete upstream archive was fetched from the Debian mirror because the primary w1.fi endpoint returned only a partial response.
- The target is hostapd's shared RADIUS wire response parser (`radius_msg_parse`) and attribute accessors used by its RADIUS client. This is an in-process parser profile; it does not start a wireless AP, drive EAPOL, authenticate a station, or claim complete hostapd client state-machine coverage.
- Clang libFuzzer/ASan instruments the parser and required hostapd utility code.

## Required gates

- 60-second preflight reaches `radius_msg_parse` and exits without sanitizer finding.
- Formal run reaches the configured 1,800-second deadline.
- Replay every frozen corpus input in a fresh fuzzer process; run 100 post-campaign smoke inputs.
- Package source archive, source lock, parser harness, build/run scripts, campaign log, corpus, replay tally, and SHA-256. `cov`/`ft` are sanitizer coverage features, not line coverage.

## Results

- Formal run completed in 1,801 seconds with 967,953,124 executions, `cov=34` / `ft=70`, 260 new units, 574 MiB peak RSS, and no crash or timeout artifact.
- The frozen final corpus replay passed 29/29 fresh-process inputs.
- The post-campaign smoke passed 100 inputs with no sanitizer finding.
- The result is specifically a parser baseline for hostapd's RADIUS response parser and attribute accessors. It is not an AP, EAPOL, station-authentication, or full RADIUS client state-machine result.

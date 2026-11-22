# UFTPD FTP benchmark acceptance

## Baseline

- Implementation: troglobit/uftpd v2.17, verified from the official stable release.
- Scope: FTP control channel over TCP. TFTP is disabled.
- Target binary: ASan-instrumented v2.17. The only source change removes the per-session fork so the fuzzer can observe session failures; it does not change FTP parsing or command behavior.
- Seeds: 8 fixed CRLF FTP transcripts; SHA-256 manifest checks pass. Pre-run replay completed all 8 with no transport errors or sanitizer findings.
- Smoke: pre-run and post-run FTP smoke both passed (220 banner, login, PWD, QUIT; target exit 0).

## Formal campaign

- Exactly one AFLNet campaign was run. It started at 2026-11-17T05:44:07Z and stopped at 2026-11-17T06:14:06Z.
- Monotonic measured duration: 1,800.043 seconds. The wrapper returned 124 because its 1,800-second deadline sent the expected stop signal; this was not a target crash. The campaign was not restarted.
- AFLNet final snapshot: 16,045 executions, 201 total paths, 41 favored paths, 11 cycles, 70.30% stability, 0.87% feedback bitmap, 0 AFLNet unique crashes, and 0 AFLNet unique hangs.
- Stability and bitmap are AFLNet feedback metrics, not source-code coverage. The stability value is low and remains an explicit limitation.

## Post-campaign queue replay and findings

- The saved replayable queue contains 201 entries. The corrected replay helper processed all entries and still returned 1 because it observed target anomalies and incomplete malformed sessions.
- 110 sessions completed the replay exchange. For 35 mutated PORT/EPRT commands the replay helper could not establish a corresponding local data endpoint; it still sent each original mutated control message to UFTPD. 91 sessions ended with no reply timeout or the target closing the control connection before a reply.
- 19 separate process exits produced LeakSanitizer reports, represented by 12 stack/size signatures. The repeated allocation sites include LIST/NLST/MLSD handling at ftpcmd.c:882 and :884, STOR at :1371, and RETR at :1219. These are real post-run findings; AFLNet's own unique-crash counter did not record them because the server stayed alive through the campaign and leak detection ran when the isolated replay process exited.
- One additional replay input ended the target with SIGPIPE (exit -13): queue id 000102. Reproducer files and hashes are in reproducers/manifest.json. The full queue and per-case logs remain in aflnet-out and queue-replay.json.

## Post-processing repair

The first queue-replay wrapper stopped before producing JSON because AFLNet copied a seed's .raw suffix into length-prefixed queue names; the old helper treated those files as raw FTP transcripts. A later partial replay also exposed strict local parsing of mutated PORT/EPRT commands. Both intermediate attempts are preserved in failed-postprocessing. The final helper identifies raw inputs by the original seed filename and forwards malformed active-endpoint commands unchanged. No campaign was rerun.

The formal-duration gate passed. The package does not claim a crash-free baseline: replay reproduced 19 sanitizer findings and one SIGPIPE exit. The queue and reproducers are included for follow-up.

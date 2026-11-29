# Acceptance record

| Gate | Evidence | Result |
|---|---|---|
| Current stable implementation | Official portable OpenNTPD 7.9p1 archive, detached signature and signed checksum list | Pass |
| Parser identity and scope | Original `src/ntp_msg.c::ntp_getmsg()` compiled into harness; only logging functions are stubbed | Pass |
| Deterministic initial corpus | 29 synthetic fixtures; manifest and `seeds/SHA256SUMS` | Pass |
| Initial replay | accepted 18; rejected 10; outside IPv4 UDP domain 1; infrastructure errors 0 | Pass |
| Short preflight | 11-second libFuzzer preflight; 4,477,854 executions; exit 0; peak RSS 409 MiB | Pass |
| Formal run | 1,801 seconds configured; 706,286,674 executions; 391,945 exec/s; no new units; peak RSS 417 MiB; exit 0 | Pass |
| Final corpus replay | 29 inputs in independent processes; accepted 18; rejected 10; outside domain 1; infrastructure errors 0 | Pass |
| Target-function source coverage | `ntp_getmsg`: 100% regions, lines, and branches from final-corpus replay | Pass |
| Crashes, hangs, sanitizer findings | No crash or timeout artifacts; formal log completed normally | Pass |
| Package integrity | Source, harness, build/run/replay scripts, seed corpus, logs, profiles, binaries, and checksums are included | Pass |

The whole `ntp_msg.c` file includes `ntp_sendmsg()` which this parser harness does not call; its file-wide coverage is intentionally not presented as parser coverage. The 65,507-byte IPv4 datagram limit is a direct-harness bound, while the daemon's network receive buffer is only 68 bytes. This package does not test kernel truncation, live UDP dispatch, or daemon behavior.

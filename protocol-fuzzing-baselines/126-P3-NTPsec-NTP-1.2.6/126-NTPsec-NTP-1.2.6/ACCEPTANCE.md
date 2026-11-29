# Acceptance record

| Gate | Evidence | Result |
|---|---|---|
| Current stable implementation | NTPsec official release 1.2.6, source archive and detached signature in `upstream/` | Pass |
| Parser identity and scope | Harness includes upstream `ntpd/ntp_proto.c::parse_packet()`; guard patch excludes unrelated translation-unit code only | Pass |
| Deterministic initial corpus | 30 source-derived fixtures; manifest and `seeds/SHA256SUMS` | Pass |
| Initial replay | accepted 16; rejected 13; outside receive-buffer domain 1; infrastructure errors 0 | Pass |
| Short preflight | 10-second libFuzzer run; exit 0; 11,830,448 executions; peak RSS 431 MiB | Pass |
| Formal run | 1,801 seconds configured; 1,784,419,472 executions; 3 new units; 990,243 exec/s; peak RSS 436 MiB; exit 0 | Pass |
| Final corpus replay | 33 files in independent processes; accepted 16; rejected 16; outside domain 1; infrastructure errors 0 | Pass |
| Instrumented target coverage | `ntp_proto.c`: regions 93.42%, lines 98.78%, branches 91.67%, functions 100% | Pass |
| Crashes, hangs, sanitizer findings | No crash or timeout artifacts; formal log completed normally | Pass |
| Package integrity | Source, harness, patch, seed corpus, logs, profiles, binaries, and this acceptance record are included; outer ZIP checksum is supplied alongside the ZIP | Pass |

The seed corpus uses only synthetic wire bytes. The acceptance result describes this parser harness and its modeled receive-buffer boundary; it is not a claim that a full NTPsec daemon or live network service was fuzzed.

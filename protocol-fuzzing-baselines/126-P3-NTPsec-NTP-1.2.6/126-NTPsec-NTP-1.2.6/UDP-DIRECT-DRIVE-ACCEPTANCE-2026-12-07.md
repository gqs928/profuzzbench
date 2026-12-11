# NTPsec 1.2.6 NTP UDP direct-drive acceptance (2026-12-07)

## Scope and implementation

The harness uses a persistent loopback UDP client/server pair. Each in-range libFuzzer input is sent as a UDP datagram; the target socket receives it and passes those received bytes to NTPsec 1.2.6's original static `parse_packet()` in `ntpd/ntp_proto.c`. The parser result is returned to the peer through the UDP socket. The parser body itself is unchanged; the compile-guard patch only excludes unrelated engine code and globals from this parser target.

NTPsec's `recvbuf.recv_buffer` is 4,168 bytes. Larger inputs are classified outside the target seam and do not count as UDP ingress. The driver does not start `ntpd`, contact an external NTP server, modify the system clock, or exercise peer selection, cryptographic authentication, or the synchronization state machine. The acceptance is for UDP ingress to the parser, not an end-to-end NTP daemon session.

## Short check

Evidence: `results/udp-direct-preflight-6s-20261206/`.

- The requested 6-second check completed in 7 seconds: 959,410 libFuzzer executions, `cov=45`, `ft=47`, two new units, peak RSS 414 MiB.
- The UDP target received 931,015 datagrams: 254,422 accepted and 676,593 rejected. Another 28,395 inputs exceeded the receive buffer and remained outside the UDP target seam. Infrastructure errors: zero.
- Final replay: 31 cases; 16 accepted, 15 rejected, one outside the receive buffer, zero infrastructure errors. Fuzzer and replay exit codes were 0.
- No ASan, UBSan or LeakSanitizer diagnostic was recorded.

## UDP formal campaign

Evidence: `results/udp-formal-30m-20261206/`.

- Completed 1,801 seconds; campaign, fuzzer and replay exit codes were 0.
- libFuzzer completed 253,278,805 executions, with `cov=45`, `ft=47`, two new units and peak RSS 433 MiB.
- The target received 245,983,181 UDP datagrams: 68,801,545 accepted and 177,181,636 rejected. A further 7,295,624 inputs exceeded the 4,168-byte receive buffer and were classified outside the seam. Infrastructure errors: zero.
- Final replay covered 32 corpus files: 16 accepted, 15 rejected, one outside the receive buffer, zero infrastructure errors.
- No ASan, UBSan or LeakSanitizer diagnostic, crash artifact or infrastructure error was recorded.
- The previous 1,802-second parser-only campaign remains separate evidence. It is not used as proof of UDP ingress.

## Build and evidence provenance

The official NTPsec 1.2.6 source archive and release signature/checksum files are preserved under `source/`; the archive SHA-256 is recorded in `results/udp-formal-30m-20261206/host-run-metadata.txt`. The fuzzer and replay use the same instrumented parser target. All result logs, corpus inputs, metadata and exit-code files are retained in this package.

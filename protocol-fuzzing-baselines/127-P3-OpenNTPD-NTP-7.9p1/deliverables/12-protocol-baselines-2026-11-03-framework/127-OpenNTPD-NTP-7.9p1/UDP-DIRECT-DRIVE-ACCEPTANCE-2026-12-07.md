# OpenNTPD 7.9p1 NTP UDP direct-drive acceptance (2026-12-07)

## Scope and implementation

The direct-drive harness sends each fuzz input through a persistent loopback UDP client/server pair. The target socket receives into a `NTP_MSGSIZE` buffer and passes the returned bytes and length to upstream `ntp_getmsg()` from `src/ntp_msg.c`. This matches the receive-buffer and parser-call shape in upstream `server_dispatch()` (`src/server.c`): `char buf[NTP_MSGSIZE]`, `recvfrom()`, then `ntp_getmsg()`. The harness returns the parser decision to the peer over UDP.

In OpenNTPD 7.9p1, `NTP_MSGSIZE` is 68 bytes. Larger wire datagrams are naturally truncated by `recvfrom()` into this buffer and the observed receive length is passed to the parser; truncation is reported separately. Inputs above the 65,507-byte IPv4 UDP payload maximum are outside the seam and are not transmitted. The harness does not start `ntpd`, build an NTP response, modify the clock, or exercise peer selection or synchronization state.

## Short check

Evidence: `results/udp-direct-preflight-5s-20261207/`.

- Requested 5 seconds; completed in 6 seconds with 674,489 libFuzzer executions, `cov=17`, `ft=19`, zero new units, and peak RSS 387 MiB.
- Target received 601,482 UDP datagrams: 402,065 parser accepts and 199,417 rejects. Of the received datagrams, 330,179 were truncated to the 68-byte server buffer. Another 73,007 inputs exceeded the UDP payload maximum and were not sent. Infrastructure errors: zero.
- Final replay: 29 files, 21 accepted, 7 rejected, one outside the UDP limit, zero infrastructure errors. Fuzzer and replay exit codes were 0.
- No ASan, UBSan or LeakSanitizer diagnostic was recorded.

## UDP formal campaign

Evidence: `results/udp-formal-30m-20261207/`.

- Completed 1,801 seconds; campaign, fuzzer and replay exit codes were 0.
- libFuzzer completed 239,093,079 executions, with `cov=17`, `ft=19`, zero new units and peak RSS 398 MiB.
- Target received 212,378,510 UDP datagrams: 139,720,786 parser accepts and 72,657,724 rejects. The receive path truncated 114,572,042 datagrams to 68 bytes. A further 26,714,569 inputs exceeded the IPv4 UDP payload maximum and were classified outside the seam. Infrastructure errors: zero.
- Final replay: 29 files, 21 accepted, 7 rejected, one outside the UDP limit, zero infrastructure errors.
- No ASan, UBSan or LeakSanitizer diagnostic, crash artifact or infrastructure error was recorded.
- The prior 1,802-second in-process `ntp_getmsg()` campaign is preserved as separate evidence and is not counted as UDP ingress acceptance.

## Build and evidence provenance

The official OpenNTPD 7.9p1 source archive and signature files are retained under `source/`. Compiler version, source digest, start/end times, requested duration, seed and exit state are stored in run metadata. Both the existing in-process profile and this UDP path target the original `ntp_getmsg()` implementation.

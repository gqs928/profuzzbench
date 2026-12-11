# Run entry: OpenNTPD 7.9p1

- Target: upstream `src/ntp_msg.c:ntp_getmsg()`.
- Entry: `./run-direct.sh OUTDIR DURATION_SECONDS SEED`.
- Transport: persistent loopback UDP pair; the target receives into a 68-byte `NTP_MSGSIZE` buffer exactly as `server_dispatch()` does, then invokes `ntp_getmsg()` on the received bytes and length.
- Reporting: received datagrams, parser accepts/rejects, receive-buffer truncations, oversize inputs outside the UDP seam, and infrastructure errors are separate counters.
- Build: `./build.sh` compiles the existing in-process profile and the UDP direct-drive fuzzer/replay with Clang ASan/UBSan and libFuzzer.
- Acceptance: see `UDP-DIRECT-DRIVE-ACCEPTANCE-2026-12-07.md`.
- Scope: no complete `ntpd` server, response generation or synchronization session.

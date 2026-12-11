# Build environment recorded for direct-drive acceptance

- Target: OpenNTPD 7.9p1; release archive and detached signature retained under `source/`.
- Clang: Debian clang 21.1.8 (7+b1).
- Direct fuzzer and replay: ASan/UBSan; libFuzzer for the campaign; LLVM profile/coverage instrumentation retained.
- Production receive shape: OpenNTPD `server_dispatch()` with `NTP_MSGSIZE` (68 bytes), `recvfrom()`, followed by `ntp_getmsg()`.

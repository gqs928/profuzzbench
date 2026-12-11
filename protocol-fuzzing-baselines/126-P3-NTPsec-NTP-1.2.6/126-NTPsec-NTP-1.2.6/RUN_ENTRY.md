# Run entry: NTPsec 1.2.6

- Target: the original static `parse_packet()` in `source/ntpsec-1.2.6/ntpd/ntp_proto.c`.
- Entry: `./run.sh OUTDIR DURATION_SECONDS SEED`.
- Transport: persistent loopback UDP client/server pair; every in-range input is sent as a datagram, received at the target socket, parsed by the upstream function, and answered to the peer with the parser result.
- Boundary: input larger than `sizeof(recvbuf.recv_buffer)` (4,168 bytes) is reported as outside the target seam and does not count as UDP ingress.
- Build: `./build.sh` configures pinned NTPsec source and compiles the fuzzer and replay tools with Clang ASan/UBSan and libFuzzer.
- Acceptance: see `UDP-DIRECT-DRIVE-ACCEPTANCE-2026-12-07.md` for the short check, 1,801-second formal direct-drive campaign and replay.
- Scope: parser over UDP ingress; no full `ntpd` daemon or clock synchronization session.

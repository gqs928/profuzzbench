# OpenNTPD 7.9p1 NTP packet parser benchmark

The target is OpenNTPD's original `ntp_getmsg()` from `src/ntp_msg.c`. Direct-drive inputs travel through a persistent loopback UDP client/server pair and are received using the same fixed buffer size (`NTP_MSGSIZE`, 68 bytes) as upstream `server_dispatch()` in `src/server.c`; the received bytes and returned length then go to `ntp_getmsg()`. The peer receives the parser decision over UDP.

The driver records datagrams truncated by the production-shaped 68-byte receive buffer separately from parser accepts/rejects. Inputs larger than the IPv4 UDP payload maximum (65,507 bytes) are classified outside the target and are not sent.

This validates the UDP ingress and parser portion of the server path. It does not start the OpenNTPD daemon or exercise NTP response construction, peer state, clock synchronization, or external servers.

## Build and run

```sh
./build.sh
./run-direct.sh OUTDIR DURATION_SECONDS SEED
```

The direct campaign retains corpus, UDP ingress counters, logs, sanitizer artifacts, metadata, and replay classification in `OUTDIR`. Scope and results are documented in [UDP-DIRECT-DRIVE-ACCEPTANCE-2026-12-07.md](UDP-DIRECT-DRIVE-ACCEPTANCE-2026-12-07.md). Cross-project lessons are maintained in the parent `基准化经验库.md`.

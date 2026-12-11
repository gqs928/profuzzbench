# 087 uWebSockets 20.81.0 direct-drive acceptance — 2026-12-05

The actual uWebSockets WebSocket service was bound to `127.0.0.1`. Every fuzz case used a real RFC 6455 HTTP Upgrade, decoded the upstream `makeChunked` envelope, and sent frame bytes over TCP. The service counted Upgrade, message, and close callbacks. The earlier in-process `WebSocketProtocol::consume()` run is retained and does not substitute for this service path.

## Short test

- Duration: 6 seconds; exit 0.
- Fuzzer: 48,502 executions, 439 new units, peak RSS 128 MiB.
- Server: 48,500 upgrades, 9,038 messages, 48,500 closes.
- Result: PASS for actual loopback TCP Upgrade and messages.

## Direct-drive formal run

- Requested 1,800 seconds; completed 1,801 seconds; exit 0.
- Fuzzer: 21,315,191 executions, 2,672 new units, peak RSS 450 MiB.
- Server: 21,315,061 upgrades, 7,259,349 messages, 21,315,061 closes.
- No ASan diagnostic, crash artifact, or timeout was reported. Upgrade and close counts match; the process exited and released its loopback listener.
- Result: PASS for this TCP service path. The original parser result remains separate.

## Pinned source and build evidence

- uWebSockets source SHA-256: `1f33f5d633a912e8c819925ca949d78723c65c66bd82a1214a273bc721a2d7ba`
- uSockets commit: `86097c490263ab662d62e8e7b541390bdec7d149`
- Harness SHA-256: `ad85e616ad54ec40a67bbffa97a8095a38c6df632a6f14771a943ec55c262a6f`
- Build script SHA-256: `c12e2e4cadcd92efed5819d879902d3a306155a2ee913ceff6491490417baca5`
- Run script SHA-256: `3df471194e71b7b22016f8c3bcd1cf7dac20d0b2e2b2be32a8e776af8d65e74a`
- Fuzzer SHA-256: `dacbdcedb7f2572df2e58c580b1d967759689e6815a884d7e94ad476cc356093`
- Formal log SHA-256: `37db9136eaf0d92d753d439410eb8620a2dcf1752b4a2b7a556f2342cbc7ea3d`

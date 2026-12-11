# NTPsec 1.2.6 NTP packet parser benchmark

This package pins the official NTPsec 1.2.6 source release. The target is the original static `parse_packet()` in `ntpd/ntp_proto.c`. A narrow patch places compile guards around unrelated engine functions and state; the parser body is retained unchanged and included by the harness.

The direct-drive profile sends each input through a persistent loopback UDP client/server pair. The target side receives the datagram and calls `parse_packet()` on the received bytes, then sends the parser decision back to the peer. Inputs larger than NTPsec's 4,168-byte receive buffer are counted as outside the target seam before transport.

This verifies UDP ingress into NTPsec's packet parser. It does not start `ntpd`, contact an external NTP peer, update the system clock, or exercise peer selection, authentication cryptography, or the daemon's synchronization state machine.

## Build and run

Install the NTPsec build prerequisites (`bison`, `pkg-config`, OpenSSL development headers), Clang with libFuzzer and sanitizer runtimes, then run:

```sh
./build.sh
./run.sh OUTDIR DURATION_SECONDS SEED
```

The runner stores fuzzer logs, UDP ingress counts, replay results, corpus and sanitizer artifacts under `OUTDIR`. The formal acceptance and limits are documented in [UDP-DIRECT-DRIVE-ACCEPTANCE-2026-12-07.md](UDP-DIRECT-DRIVE-ACCEPTANCE-2026-12-07.md). Cross-project experience is recorded in the parent `基准化经验库.md`.

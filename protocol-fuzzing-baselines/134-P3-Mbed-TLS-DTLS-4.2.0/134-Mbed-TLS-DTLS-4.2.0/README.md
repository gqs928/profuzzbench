# Mbed TLS 4.2.0 DTLS direct-drive baseline

This package fuzzes Mbed TLS's upstream DTLS server handshake and record parser after each input arrives as a real loopback UDP datagram. The wrapper passes the received datagram into the upstream `fuzz_dtlsserver` handshake entry and returns server output to the UDP client. It reuses the official `dtlsserver` seed corpus.

Run `./build.sh` after CMake 4.4.5 and Clang 21 are available on `PATH`. The build creates `results/build/fuzz_dtlsserver_udp`. For an isolated direct-drive run, use:

```sh
ASAN_OPTIONS=detect_leaks=0 results/build/fuzz_dtlsserver_udp \
  -max_total_time=1800 -max_len=1476 \
  results/direct-udp-formal-30m/corpus
```

The UDP path, campaign, corpus replay, counts, and scope limitations are recorded in `ACCEPTANCE.md`. The earlier in-process campaign remains separately archived under `results/formal-30m/` and does not substitute for the loopback UDP campaign.


## Standard direct-drive entry

Use `./run.sh OUTDIR DURATION_SECONDS SEED` to run the loopback UDP DTLS server harness. It builds the executable when missing, then records artifacts and logs in a fresh output directory.

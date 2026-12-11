# Mbed TLS 4.2.0 DTLS direct-drive acceptance

## Target and path

- Official source archive SHA-256: `2bed9d713b4668f76553b097e72b8aa30bc8f112a940d7ae228d524bbde6ffea`.
- Target: upstream `programs/fuzz/fuzz_dtlsserver.c`, built with `MBEDTLS_PLATFORM_TIME_ALT` as in the upstream fuzz profile.
- Driver: `fuzz/fuzz_dtlsserver_udp.c`. Each generated input is sent through a loopback UDP socket, received by a separate bound loopback UDP socket, then passed to the upstream DTLS handshake/parser entry. The upstream send callback returns server datagrams to the client socket.
- Scope: real UDP ingress, DTLS handshake/parser invocation, and UDP response path. The upstream fuzz entry resets handshake state for each datagram; this campaign does not claim a multi-datagram stateful DTLS session or a full certificate-authenticated client exchange.
- Compiler/runtime: Clang/Clang++ 21.1.8, CMake 4.4.5, LLVM libFuzzer 21, AddressSanitizer. `ASAN_OPTIONS=detect_leaks=0` was used; AddressSanitizer checks remained enabled.

## Short direct-drive check

The valid upstream DTLS seed completed 20 fuzz iterations. All 20 inputs were sent and received over UDP and entered the target; the server emitted 17 datagrams and the client received all 17. There were 0 socket errors. The run exited 0. Evidence: `results/direct-udp-short-20261207/run.log`.

## Direct UDP formal campaign

The 1,801-second formal run exited 0 after 43,092,939 executions (about 23,927 exec/s average). All 43,092,939 inputs were sent and received over UDP and entered the DTLS target. The server emitted 22,045,157 UDP datagrams and the client received all 22,045,157; socket errors: 0. Final libFuzzer statistics were `cov=854`, `ft=1641`, with 480 retained engine corpus entries (490 files in the archived campaign corpus) and 409 MiB peak RSS. No AddressSanitizer finding or crash artifact was produced. Exact command and live log: `results/direct-udp-formal-30m/run-parameters.txt` and `results/direct-udp-formal-30m/run.log`.

## Final corpus replay

Independent libFuzzer merge/replay processed all 490 final corpus files through the same UDP and target path; 490 datagrams were sent and received and 490 target calls were recorded. The server sent 307 response datagrams, all 307 reached the client, and there were 0 socket errors. Replay exited 0. Evidence: `results/direct-udp-replay-20261207/replay.log`.

## Prior in-process result

The older in-process campaign remains at `results/formal-30m/`: 1,801 seconds, 48,494,862 executions, `cov=836` / `ft=1514`, and its own replay and smoke evidence. It exercises the same upstream DTLS fuzz entry without UDP and is retained as historical evidence; it is not counted as the direct-drive campaign above.


## Common entry refresh — 2026-12-10

`./run.sh OUTDIR DURATION_SECONDS SEED` was short-tested with `3 134` and exited 0. The run completed 14,603 executions; all 14,603 fuzz inputs were sent and received over loopback UDP and entered the upstream DTLS server target. The server emitted 7,671 datagrams, all 7,671 were received by the client, and socket errors were zero. Existing 1,801-second direct UDP formal and 490-input replay cover the same target path.

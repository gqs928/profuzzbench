# Direct SIP entry

This entry sends each fuzz input from a loopback UDP client to a PJSIP 2.17 UDP transport bound to loopback on an ephemeral port. PJSIP receives and parses the SIP message; accepted requests are answered with PJSIP-generated SIP responses. The fuzzer records UDP packets sent, requests delivered to the application module, responses accepted by the transport, and replies observed by the client.

## Build and run

The native build requires Clang/LLVM with libFuzzer and AddressSanitizer, GNU make, `unzip`, and the normal pjproject build dependencies (OpenSSL, zlib, UUID, and pthreads). Build with `./build-direct-sip.sh`, then run `./run-direct.sh OUTDIR DURATION_SECONDS SEED`. `./Dockerfile.direct` and `./run-direct-container.sh` provide a pinned container recipe; the local entry check used the native build.

The upstream 15 SIP seeds are retained, along with `direct-driver-smoke.sip`, a valid OPTIONS request using `rport` so the request/response loopback can be measured. Each fuzzer input is bounded to 5,120 bytes. The entry checks target survival and direct request/response activity; the formal acceptance record separately reports libFuzzer coverage, runtime, and findings.

## Scope

The network path covers PJSIP's UDP receive transport, production SIP message parser, and response generation. It does not establish a completed registration, call, or authentication exchange. The older in-process parser campaign remains a separate accepted result and is not presented as evidence that the UDP transport received fuzz traffic.

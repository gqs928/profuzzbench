# PJSIP SIP parser native fuzz baseline

This profile benchmarks the upstream PJSIP 2.17 `tests/fuzz/fuzz-sip.c` harness with LLVM libFuzzer and AddressSanitizer. It exercises SIP parsing and selected transaction/authentication/dialog paths in process; it does not start a SIP server or measure network-state responses.

The historical in-process parser campaign is preserved and reproducible with `./build-inprocess.sh` and `./run-inprocess.sh OUTDIR DURATION_SECONDS SEED`. Its accepted 30-minute result remains separate from the current direct network entry. Native libFuzzer metrics are used for both profiles; AFLNet-specific stability and bitmap fields do not apply.

The 60-second preflight passed with 661,112 executions. The formal libFuzzer run completed 1,865 seconds against a requested 1,800 seconds, reaching 7,840,988 executions, 1,519 covered edges, and 6,843 features with no sanitizer or crash markers. The final image passed a 10-second smoke with the corrected metrics summary: 115,149 executions and 1,385 covered edges. See `ACCEPTANCE.md` for corpus growth, peak RSS, and the outer wall-clock span.

## Direct SIP network entry

The standard `./build.sh` entry builds the instrumented PJSIP libraries and `fuzz-sip-network`; `./run.sh OUTDIR DURATION_SECONDS SEED` sends each fuzz input as a real loopback UDP datagram into PJSIP's UDP transport. For example, `./run.sh results/direct-30m 1800 75`. The wrapper builds automatically if the target binary is absent. `./run-direct.sh` exposes the same runner without the build check. PJSIP parses accepted SIP requests and sends a protocol response; the harness records sent packets, parsed requests, generated responses, and received replies. The included `direct-driver-smoke.sip` has an `rport` Via parameter so the short check can verify the response path.

This direct entry exercises UDP receive, SIP message parsing, and response generation. It does not claim a complete registration, call, or authentication exchange. `Dockerfile.direct` provides a pinned container build (`docker build -f Dockerfile.direct -t pjsip-sip-direct:2.17 .`); the current entry check used the native build.

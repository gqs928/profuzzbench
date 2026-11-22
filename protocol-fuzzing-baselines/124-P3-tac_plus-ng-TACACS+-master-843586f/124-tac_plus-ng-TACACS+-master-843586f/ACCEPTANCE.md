# Acceptance record

Target: TACACS+ AUTHEN/AUTHOR/ACCOUNTING request-body validators in tac_plus-ng.

Source pin: official repository https://github.com/tacplus-ng/event-driven-servers, verified master commit 843586f39e706ccc502a034c013ac7e85d8e9b7f on 2026-11-21. This branch has no numbered stable release; the commit SHA is the baseline version.

Formal run: requested 1,800 seconds; host wrapper elapsed 1,837.685 seconds; libFuzzer recorded 1,837 seconds and 1,229,589,076 executions, with cov=48, ft=54. Fuzzer and container exit codes are 0. Every logged interval reports zero crash, timeout and OOM. No crash artifacts or ASan/UBSan findings were emitted. ASan printed only a startup warning that its external symbolizer path was unavailable; no finding needed symbolization.

Replay: 36/36 final-corpus inputs were classified by the sanitizer-enabled replay binary: 15 BODY_ACCEPTED, 21 BODY_REJECTED, 0 outside the target seam, and 0 infrastructure errors. The four independent short-body boundary probes were all rejected, with 0 accepted, 0 outside-target and 0 infrastructure errors.

Scope limit: the harness reaches the three upstream body-length validators on packet representations after decryption. It does not cover wire decryption, TCP/TLS, daemon state, authentication or policy. cov and ft are engine feedback counters, not line coverage. An accepted body is not a successful protocol session.

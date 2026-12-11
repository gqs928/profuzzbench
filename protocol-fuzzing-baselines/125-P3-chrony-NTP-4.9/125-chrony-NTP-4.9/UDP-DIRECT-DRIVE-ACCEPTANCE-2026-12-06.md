# chrony 4.9 NTP UDP direct-drive acceptance (2026-12-06)

## Scope

The harness uses a persistent loopback UDP client/server pair. Each libFuzzer input is sent as a UDP datagram to the target socket; the received datagram is passed to chrony 4.9's original static `parse_packet()` implementation from `ntp_core.c`, and the local peer receives a response containing the parser result. The harness includes the original translation unit and links the original `NEF_ParseField()` implementation. It does not start `chronyd`, contact an external NTP server, adjust the system clock, or exercise peer selection, synchronization, authentication cryptography, or daemon state machines. Acceptance therefore proves UDP transport into the selected NTP parser, not a complete NTP client/server session.

## Short check

Evidence: `results/udp-preflight-validated-5s-20261206/`.

- libFuzzer completed 819,159 executions in 6 seconds; peak RSS 219 MiB; `cov=56`, `ft=131`, 106 new units.
- The UDP target received 818,998 datagrams: 157,346 parser accepts, 661,652 rejects, zero outside-seam inputs.
- Fuzzer and replay exited 0. Replay classified the corpus as 24 accepted, 54 rejected, one outside-seam input, and zero infrastructure errors.
- No ASan, UBSan, or LSan diagnostic was recorded.

## Direct UDP formal campaign

Evidence: `results/udp-formal-30m-20261206/`.

- The campaign completed in 1,801 seconds; container and fuzzer exit codes were 0.
- libFuzzer completed 219,048,564 executions; `cov=57`, `ft=182`, 290 new units, peak RSS 530 MiB.
- The UDP target received 216,696,987 datagrams: 29,186,768 parser accepts, 187,510,219 rejects, zero outside-seam inputs.
- Final replay exited 0. It classified 120 inputs through UDP (41 accepted, 79 rejected), one input outside the target seam, and zero infrastructure errors. The seam case was larger than `sizeof(NTP_Packet)` and intentionally did not enter UDP.
- No ASan, UBSan, or LSan diagnostic, crash artifact, or infrastructure error was recorded.
- The earlier 1,801-second in-process parser campaign remains separate evidence and is not counted as UDP direct-drive proof.

## Build and cleanup

The Docker image was built from the pinned chrony 4.9 archive whose SHA-256 is recorded in `TARGET-SCOPE.md` and run metadata. Both campaigns use isolated, disposable containers. The target image was removed after the evidence was packaged; `results/CLEANUP.txt` records the cleanup.

# tftp-hpa TFTP 7.2 — formal run acceptance

The single formal AFLNet campaign completed 1,801.023 seconds. No formal rerun was made. The campaign fuzzer exited 0; its timer wrapper recorded the expected 124 after the 1,800-second stop signal. The outer container command exited 1 only after the campaign, when the original replay helper encountered an oversized UDP testcase. This post-campaign issue and its corrected verification are documented in `post-run-adjustment.md`.

## Evidence

- Target: upstream tftp-hpa tag `tftp-hpa-7.2`, commit `af23362c585b4904e51354d1e3faacc01ee85296`. Build, target-binary and script hashes are recorded in `build-lock.txt`.
- AFLNet: 13,206 executions; 119 queue entries; 108 paths found; 11 cycles; 86.58% stability; 1.14% bitmap feedback; zero unique crashes and zero unique hangs.
- AFLNet recorded 91 `variable_behavior` queue entries. The campaign did not establish a root cause for this variability; it is reported as an unresolved stability limitation rather than hidden or treated as a crash.
- Corrected full-queue replay: 119/119 inputs classified; 117 UDP datagrams sent; two datagrams (170,699 and 341,567 bytes) rejected by the local IPv4 UDP payload limit before reaching tftp-hpa; zero other transport errors and zero response errors; the target survived all replay cases. It observed 111 responses and six response timeouts, retained per testcase in `replay/queue-replay.json`.
- Post-run valid RRQ smoke passed with a 79-byte DATA response (opcode 3) from the server-selected TID port; the server remained alive.
- All 11 canonical seed hashes passed the post-run check. The formal run manifest and initial copied seed set are retained.
- The exact `run.sh`, `replay.py`, and `smoke.py` used by the built image are retained under `script-snapshot/` and match `build-lock.txt`. The profile's current replay helper has the post-run EMSGSIZE handling documented in `post-run-adjustment.md`.

## Scope and metric note

This is a TFTP server campaign using one UDP datagram per testcase. `bitmap_cvg` is AFLNet feedback, not source-line coverage. Single-datagram replay does not reconstruct a multi-packet TFTP transfer or its prior TID state; response timeouts are retained by testcase and are not, by themselves, target failures.

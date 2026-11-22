# dnsmasq TFTP 2.93 — formal run acceptance

The existing formal AFLNet campaign is accepted. It was not rerun. The user confirmed that the 1,796-second AFLNet interval is sufficient. The runner's monotonic wall interval records 1,797 seconds because it also includes graceful shutdown; AFLNet's start_time to last_update interval is 1,796 seconds.

## Evidence

- Target: upstream dnsmasq 2.93, TFTP over loopback UDP/69, with --tftp-single-port; build and source hashes are in build-lock.txt.
- AFLNet exit code: 0; wrapper exit code: 124, the expected timer-triggered stop after the configured 1,800-second interval.
- AFLNet: 13,214 executions, 195 queue entries, 184 paths found, 100.00% stability, 1.91% bitmap feedback, zero unique crashes, and zero unique hangs.
- Queue replay: 195/195 inputs accounted for; 194 datagrams sent; no socket or response errors; target survived. One 78,272-byte mutation is larger than the IPv4 UDP payload limit (65,507 bytes), so the host transport rejected it before it reached dnsmasq. This is recorded as a transport limitation, not a target failure.
- The replay observed 184 responses and 10 timeouts. TFTP inputs that need an established transfer TID/state and malformed or incomplete inputs can legitimately produce no response in this one-datagram replay model; outcomes are retained per input in replay/queue-replay.json.
- Post-run valid RRQ smoke passed with a 79-byte DATA response (opcode 3); the dnsmasq process remained alive.
- All 11 canonical seed hashes passed the post-run check. The initial seed manifest and copied input seeds are retained with the campaign results.

The exact run.sh, replay.py, and smoke.py embedded in the campaign image are preserved under script-snapshot/ and match the hashes in build-lock.txt. Current profile scripts include post-run robustness/timing adjustments; their relationship to the formal run is described in post-run-adjustment.md.

## Scope and metric note

This is a TFTP server campaign with one UDP datagram per testcase. bitmap_cvg is AFLNet's feedback bitmap metric, not source-line coverage. Queue replay uses an isolated fresh dnsmasq process and records each UDP outcome; it is not a claim that multi-packet TFTP transfer state was reconstructed.

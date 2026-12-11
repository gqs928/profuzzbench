# Acceptance: Linux LIO iSCSI 7.3.6

The official Linux 7.3.6 source archive SHA-256 is locked in `source-lock.json`. An independent KCOV/KASAN output tree built `bzImage` and the `target_core_mod`, `target_core_file`, and `iscsi_target_mod` modules with configfs enabled. The rootless QEMU TCG guest loaded LIO, configured a fileio backstore and TCP/3260 portal, and reported `LIO_READY`.

The profile adds an iSCSI KCOV subsystem handle and remote coverage enrollment around the LIO login receive/negotiation and PDU receive worker paths. The guest-side mutational harness connects to a host TCP relay, which forwards to the guest through QEMU hostfwd. This arrangement produced target remote coverage while retaining the independently verified host Login Request/Response path. The relay and QEMU guest are implemented in `fuzz/host-tcp-relay.py` and `fuzz/run-qemu-guest.sh`.

Formal campaign: 1,800 guest seconds, 109,806 executions, 228,798,380 accumulated coverage entries, 26,164 maximum entries per input, 2,179 new PCs, 62 corpus inputs, 99,273 Login Responses, and 10,533 rejected/no-response inputs. The corpus replay pass processed all 62 saved inputs; 59 received Login Responses and 3 were rejected or timed out without a response. A fixed valid Login Request passed 100/100 post-run smoke attempts. No KASAN report, warning, oops, or panic was observed in `work/qemu-campaign-console.log`.

The result covers initial Login Request parsing/negotiation and response behavior only. It does not establish a completed login session or cover authentication continuation, SCSI command PDUs, or the full initiator/target state machine. The replay no-response cases remain part of the delivered corpus and should be triaged before being interpreted as target defects.

To reproduce, build the kernel with `fuzz/build-kernel.sh`, build a static fuzzer into `work/kcov_iscsi_fuzzer`, assemble the initramfs with `fuzz/make-initramfs.sh`, start `python3 fuzz/host-tcp-relay.py`, then boot `fuzz/run-qemu-guest.sh`. The guest campaign duration is configured in `fuzz/guest-init.sh`. Corpus and console evidence are stored under `work/`.


## Unified entry short check (2026-12-08)

The unified `run.sh` entry completed a 3-second guest campaign with system QEMU 11.1.3 and exit 0. The guest reached `LIO_READY`; the instrumented relay logged 96 iSCSI connections, 14,976 client-to-target bytes, and 3,632 target-to-client bytes. KCOV recorded 78 fuzz executions and 1,427 new PCs; 55 inputs received Login Responses. The final corpus replay processed 18 inputs, 15 receiving responses and 3 rejected or receiving no response. No KASAN report, warning, oops, or panic appeared in this short run. Full console, relay, parameter, exit, and replay evidence is in `results/direct-entry-short-20261208-system-qemu-r2/`. The earlier QEMU assertion at entry is retained under `results/direct-entry-short-20261208/exit-code`; the runner now defaults to system QEMU and still allows an explicit `QEMU_BIN`. The prior 1,800-second campaign is reused for the same Login parser and remote KCOV path; no new formal campaign was run.

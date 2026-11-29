# Acceptance: Linux LIO iSCSI 7.3.6

The official Linux 7.3.6 source archive SHA-256 is locked in `source-lock.json`. An independent KCOV/KASAN output tree built `bzImage` and the `target_core_mod`, `target_core_file`, and `iscsi_target_mod` modules with configfs enabled. The rootless QEMU TCG guest loaded LIO, configured a fileio backstore and TCP/3260 portal, and reported `LIO_READY`.

The profile adds an iSCSI KCOV subsystem handle and remote coverage enrollment around the LIO login receive/negotiation and PDU receive worker paths. The guest-side mutational harness connects to a host TCP relay, which forwards to the guest through QEMU hostfwd. This arrangement produced target remote coverage while retaining the independently verified host Login Request/Response path. The relay and QEMU guest are implemented in `fuzz/host-tcp-relay.py` and `fuzz/run-qemu-guest.sh`.

Formal campaign: 1,800 guest seconds, 109,806 executions, 228,798,380 accumulated coverage entries, 26,164 maximum entries per input, 2,179 new PCs, 62 corpus inputs, 99,273 Login Responses, and 10,533 rejected/no-response inputs. The corpus replay pass processed all 62 saved inputs; 59 received Login Responses and 3 were rejected or timed out without a response. A fixed valid Login Request passed 100/100 post-run smoke attempts. No KASAN report, warning, oops, or panic was observed in `work/qemu-campaign-console.log`.

The result covers initial Login Request parsing/negotiation and response behavior only. It does not establish a completed login session or cover authentication continuation, SCSI command PDUs, or the full initiator/target state machine. The replay no-response cases remain part of the delivered corpus and should be triaged before being interpreted as target defects.

To reproduce, build the kernel with `fuzz/build-kernel.sh`, build a static fuzzer into `work/kcov_iscsi_fuzzer`, assemble the initramfs with `fuzz/make-initramfs.sh`, start `python3 fuzz/host-tcp-relay.py`, then boot `fuzz/run-qemu-guest.sh`. The guest campaign duration is configured in `fuzz/guest-init.sh`. Corpus and console evidence are stored under `work/`.

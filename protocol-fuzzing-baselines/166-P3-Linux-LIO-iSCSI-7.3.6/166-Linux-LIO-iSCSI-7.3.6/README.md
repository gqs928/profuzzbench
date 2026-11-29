# Linux LIO iSCSI target profile

Linux 7.3.6 LIO target core and iSCSI fabric, built with KCOV/KASAN in an isolated output directory and booted under rootless QEMU TCG. An iSCSI KCOV remote handle enrolls asynchronous LIO worker paths. The 1,800-second initial Login Request campaign completed 109,806 executions, recorded 2,179 new PCs, retained 62 corpus inputs, replayed all 62 (59 Login Responses), and passed 100/100 fixed Login smoke attempts. No KASAN report or kernel crash was observed.

Scope is initial Login parsing/negotiation and response handling only; this is not a full iSCSI session or SCSI command benchmark. The host has no `/dev/kvm`; this guest uses TCG. Profile 158's source was not modified. Source identity, build steps, campaign results, replay outcomes, and scope limits are recorded in `source-lock.json`, `STATUS.md`, and `ACCEPTANCE.md`.

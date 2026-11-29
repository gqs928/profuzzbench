# FreeBSD NFS 15.0.0 status

## Lock

- Upstream: `https://github.com/freebsd/freebsd-src`
- Release branch/tag: `release/15.0.0`
- Locked commit: `52f8c56b66b5c83be3711351b117223954092b52`
- Target: FreeBSD kernel NFS server/client paths

## Result

Status: **complete for the FreeBSD 15.0 NFSv3 GETATTR server profile**.

The release commit is locked. The official FreeBSD 15.0-RELEASE BASIC-CLOUDINIT UFS qcow2 was downloaded and verified against the published SHA-256; `xz -t` passed. Its expanded size is 2,628,714,496 bytes. The backing image was split across `/tmp` and `/dev/shm` and exposed through the checked-in read-only NBD concatenation server; QEMU 11.1.2 TCG used a sparse snapshot overlay. Egress was disabled during first boot to avoid the image's update check delaying guest initialization. The guest ran FreeBSD 15.0-RELEASE GENERIC; no `/dev/kvm` is available.

An NFSv3 export was configured in the guest. MOUNT v3 returned a server-issued 28-byte filehandle; AUTH_SYS GETATTR returned RPC accept status 0 and NFS status 0. A DTrace FBT collector uses newline-delimited handler/VFS function names as per-request feedback and admits inputs that add previously unseen functions. The 1,800-second campaign completed 74,621 executions and 74,621 RPC responses, discovered 37 handler/VFS function features, and retained 8 corpus samples (7 feedback additions). A separate post-campaign probe completed 336 executions with 35 observed function features and 4 feedback additions, confirming the attribution path remains active.

The frozen 8-file corpus replayed with 8/8 RPC responses, and the post-run GETATTR smoke passed 100/100. The coverage signal is FreeBSD DTrace FBT function coverage, not KCOV/PC coverage; results are limited to NFSv3 GETATTR argument/filehandle mutation and do not claim broad NFS operation coverage. Detailed evidence is in `results/formal-fuzz-1800s.log`, `results/per-input-feedback-probe.log`, `results/final-corpus-replay.log`, and `results/post-run-smoke-100.log`. No Docker image was created.

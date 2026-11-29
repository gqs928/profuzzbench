# Linux NFSD 7.3.6 status

## Lock

- Upstream stable source: `https://cdn.kernel.org/pub/linux/kernel/v7.x/linux-7.3.6.tar.xz`
- Version: Linux 7.3.6
- Source SHA-256: `8183d475a76a0faffa92d6cd500af421f589dfd0300a0f1060bb875e11d45723`
- Target: Linux kernel NFSD/NFS server path

## Result

Status: **complete for the NFSv3 GETATTR server path tested by this profile**.

A separate Linux 7.3.6 KCOV/KASAN kernel was built with `CONFIG_NFSD=m`, NFSv3, and `CONFIG_KCOV_INSTRUMENT_ALL`; a rootless QEMU TCG guest boots `nfsd.ko`. The initramfs starts `rpc.mountd` and `exportfs`, exports `/export`, and exposes TCP/UDP 2049. The fuzzer obtains an actual NFSv3 filehandle through MOUNT v3 before issuing GETATTR. The profile is separate from the ksmbd kernel configuration, and the ksmbd source was not modified.

The MOUNT v3 probe returned a 28-byte filehandle, GETATTR received an RPC response, and `/proc/net/rpc/nfsd` counted GETATTR calls. The 1,800-second formal campaign completed with 219,008 executions, 267 new KCOV PCs, 44 corpus entries, and 219,009 RPC responses including the GETATTR preflight. No KASAN report, `BUG`, or oops was observed. The guest does log a nonfatal client-recovery tracking message because `nfsdcld` is not running; NFSv4 state recovery is outside this NFSv3 profile. The frozen 44-file final corpus replayed with 44/44 responses; the post-run GETATTR smoke passed 100/100.

Scope is NFSv3 GETATTR and mutation of its RPC arguments/filehandle, not NFSv4, a complete NFS client workflow, or broad operation-specific seed coverage. Evidence is in `results/formal-fuzz-1800s.log`, `results/final-corpus-replay.log`, and `results/post-run-smoke-100.log`; earlier reachability probes are retained for diagnosis. No Docker image was created.

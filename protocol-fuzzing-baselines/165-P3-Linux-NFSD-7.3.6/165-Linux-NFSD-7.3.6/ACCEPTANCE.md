# Linux NFSD 7.3.6 acceptance

**Result: complete for the stated NFSv3 GETATTR profile.** A separate KCOV/KASAN Linux 7.3.6 kernel with `CONFIG_NFSD=m` boots under rootless QEMU TCG. Guest `rpc.mountd`/`exportfs` provide a real export and MOUNT v3 filehandle; GETATTR replies and NFSD procedure counters confirm handler reachability.

The formal run completed 1,800 seconds with 219,008 executions, 267 new KCOV PCs, 44 corpus entries, and 219,009 responses. Final corpus replay passed 44/44; post-run smoke passed 100/100. No KASAN report, `BUG`, or oops was observed. The guest logs a nonfatal client-recovery tracking message because `nfsdcld` is not running; NFSv4 state recovery is outside scope. Evidence: `results/formal-fuzz-1800s.log`, `results/final-corpus-replay.log`, and `results/post-run-smoke-100.log`. The profile targets NFSv3 GETATTR argument mutation and does not claim NFSv4 or full operation coverage. Build and launch scripts are in `fuzz/`.

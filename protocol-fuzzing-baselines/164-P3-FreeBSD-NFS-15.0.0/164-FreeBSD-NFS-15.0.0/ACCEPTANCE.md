# FreeBSD NFS 15.0.0 acceptance

**Result: complete for NFSv3 GETATTR.** The FreeBSD source commit is pinned, and the official 15.0-RELEASE BASIC-CLOUDINIT qcow2 SHA-256 was verified. QEMU 11.1.2 TCG booted the guest with a split NBD backing image and sparse snapshot overlay. MOUNT v3 returned a server-issued 28-byte filehandle; AUTH_SYS GETATTR succeeded.

DTrace FBT supplies newline-delimited NFS RPC handler/VFS function names as per-input feedback. The 1,800-second campaign completed 74,621 executions / 74,621 responses, observed 37 unique function features, and retained 8 corpus files including 7 feedback additions. Frozen corpus replay passed 8/8; post-run GETATTR smoke passed 100/100. This is function-level coverage and does not equal KCOV/PC coverage. Scope is NFSv3 GETATTR RPC argument/filehandle mutation; it does not claim broad operation coverage. No Docker image was created.

Evidence: `results/formal-fuzz-1800s.log`, `results/per-input-feedback-probe.log`, `results/final-corpus.SHA256SUMS.txt`, `results/final-corpus-replay.log`, and `results/post-run-smoke-100.log`.

## Unified direct-drive entry

The reusable QEMU launcher is `run.sh`; see `RUN_ENTRY.md` for the verified official guest image requirements and invocation. Its 2026-12-05 QEMU TCG entry check completed a 3-second NFSv3 GETATTR campaign with 125/125 RPC responses, 34 FBT features, a 4-file corpus, 4/4 replay, and 100/100 post-smoke responses, exit 0. Raw r3 logs and parameters are under `results/unified-entry-check-2026-12-05/`. This short check reuses the existing 1,800-second formal result above.

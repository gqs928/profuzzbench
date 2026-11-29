# Linux ksmbd 7.3.6 SMB Fuzz Baseline

Recommended-order item 158. The official Linux 7.3.6 source archive is pinned by SHA-256 in `SOURCE-LOCK.txt`; the kernel was built with KCOV, KASAN, and ksmbd enabled and run in rootless QEMU TCG with syzkaller.

The target is the in-kernel ksmbd SMB server. The manager used a TCP/445 SMB2 NEGOTIATE seed and an allowlist for TCP socket, connect, write, read, and close syscalls. An SMB2_10 NEGOTIATE smoke received a successful 224-byte response. This is a bounded initial syzkaller baseline, not a claim of broad SMB command coverage or source-line coverage.

The manager ran for 30m39s; its QEMU guest ran for 29m38s before shutdown. The last captured periodic manager summary, at about 27 minutes, reported 4,819 executions, corpus 41, coverage 2,726, and 175 executions/minute. The final on-disk database contains 41 programs (5.8 KiB; mean 3 calls/program). No crash candidate, KASAN report, or kernel panic was observed. All 41 final-corpus programs replayed successfully with `syz-execprog`; a post-run SMB2 NEGOTIATE smoke also succeeded. See `ACCEPTANCE.md` and `results/`.

See `ACCEPTANCE.md`, `RUN-CONFIG.txt`, `SOURCE-LOCK.txt`, `kernel-config-7.3.6`, the seed under `seeds/`, and `results/` for evidence. No Docker image or container was created; Docker was unavailable.

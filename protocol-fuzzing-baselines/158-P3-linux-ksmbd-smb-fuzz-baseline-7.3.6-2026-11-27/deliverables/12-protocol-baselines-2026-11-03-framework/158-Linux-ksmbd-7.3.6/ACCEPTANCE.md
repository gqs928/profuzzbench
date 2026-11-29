# Acceptance: Linux ksmbd SMB 7.3.6

- **Source:** official Linux 7.3.6 archive SHA-256 `8183d475a76a0faffa92d6cd500af421f589dfd0300a0f1060bb875e11d45723`; checksum and XZ integrity verified.
- **Target and scope:** in-kernel ksmbd SMB server, reached over guest loopback TCP/445. The initial protocol seed sends SMB2_10 NEGOTIATE. Mutations are driven by syzkaller over TCP socket/connect/write/read/close syscalls. This is not a coverage claim for all SMB commands, authentication, signing, or share operations.
- **Instrumentation and VM:** Linux 7.3.6 with KCOV and KASAN; rootless QEMU TCG; 2 vCPU and 2 GiB guest RAM.
- **Protocol smoke:** SMB2 NEGOTIATE returned a 224-byte SMB response with status `0x00000000`. The smoke ran through an SSH tunnel to guest TCP/445 while the manager VM was live.
- **Formal run:** manager process duration 30m39s; QEMU guest lifetime 29m38s. Last captured periodic status, at about 27 minutes, reported 4,819 executions, corpus 41, coverage 2,726, and 175 executions/minute. The shutdown was requested before a later periodic summary, so no exact final execution count is claimed.
- **Final corpus:** 41 programs, 5.8 KiB database, average 3 calls/program; `syz-db bench` completed. Database SHA-256 is recorded alongside the file.
- **Findings:** manager crash directory was empty; no KASAN report or kernel panic was observed in the live guest before shutdown. This is not a claim that every possible failure mode was ruled out.
- **Final-corpus replay:** all 41 unpacked final-corpus programs were passed to `syz-execprog` with `-repeat=1`; it reported `parsed 41 programs` and returned exit code 0 after printing all 41 executions. Replay ran in a separate auxiliary QEMU guest against the same kernel and ksmbd configuration. See `results/corpus-replay.txt`.
- **Post-run smoke:** after the formal run stopped, an auxiliary guest smoke sent SMB2_10 NEGOTIATE over an SSH tunnel and received a 224-byte response with status `0x00000000`; see `results/protocol-smoke.log`.
- **Cleanup:** syz-manager and QEMU were stopped. Docker commands confirmed the daemon is unavailable, so no container or image was created for this item.

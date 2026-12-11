# Acceptance — OpenMUC j60870 1.8.0

- **Release:** 1.8.0, the latest stable release on the official OpenMUC download page when checked on 2026-11-21. Source and runtime archive hashes are in `UPSTREAM.txt` and `SHA256SUMS.txt`.
- **Scope:** in-process IEC 60870-5-104 APCI framing and ASDU decode paths. The harness reads up to eight concatenated APDUs, then calls `ASdu.decode` for I-format frames. It does not exercise TCP connection/session state, timers, or application callbacks.
- **Build/runtime:** Eclipse Temurin OpenJDK 21.0.13.1; upstream sources compiled with `javac --release 11`. Docker base digest and exact image ID are in `results/build/BUILD-LOCK.md`.
- **Fuzzer:** Jazzer 0.30.0, standalone; Java bytecode coverage feedback. The target catches declared `IOException` parser rejections but leaves unchecked exceptions visible to Jazzer. The formal run used `--keep_going=0` to continue to the fixed timer after recording a unique exception.
- **Initial corpus:** 96 deterministic APDUs. 83 ASDU fixtures were reused from the #115 lib60870-C 2.4.1 parser corpus and wrapped in IEC-104 I-format APCI; 13 additional inputs cover U/S control frames, truncation, invalid lengths, leading noise, and concatenated frames. These are parser-driving fixtures, not packet captures. The full manifest records hashes and construction basis.
- **Initial replay:** 96/96 files invoked. 95 completed without an uncaught runtime exception; one Type 102 `C_RD_NA_1` input triggered the finding described in `results/formal/CRASH-TRIAGE.md`.
- **Formal:** 2026-11-21 03:19:58.864159389–03:50:02.412492710 UTC; wrapper duration 1,803.577 seconds, Jazzer timer 1,801 seconds; exit 0; 177,564,088 executions, 98,591 average executions/second, `cov=853`, `ft=2806`, 8,018 new units, peak RSS 910 MiB.
- **Final queue replay:** 663/663 files invoked in a fresh uninstrumented JVM. 662 completed without an uncaught runtime exception; the single reproducible Type 102 exception remained.
- **Findings:** one deduplicated Java exception (`8e25a6e8ef3ed547`), reproduced in a fresh process from a 15-byte input. No other unique exception was reported. This is an implementation behavior finding, not a security severity assessment. Jazzer's first preflight attempt also exposed that its standalone Java reproducer path must be writable; the successful preflight/formal runs set `--reproducer_path` to the mounted artifacts directory.

The Java coverage counters are instrumentation feedback, not line coverage. This completed baseline records a reproducible parser exception rather than suppressing it; the per-protocol package contains no copy of the central framework experience entry.


## 2026-12-06 — IEC-104 loopback TCP direct-drive path

The added network profile starts the upstream IEC-104 `Server` bound to loopback, permits Jazzer's SSRF detector only for that ephemeral local listener, performs STARTDT act/con, and sends each fuzz input over a fresh TCP connection. The server reports accepted connections and decoded ASDU callbacks. The original in-process APCI/ASDU profile remains a distinct scope.

The 6-second entry run exited 0 after 739 fuzz executions (including 96 initial corpus invocations), 738 accepted connections, and 74 ASDU callbacks. The first two harness attempts are retained under `network-build/results/diagnostics/` and excluded: one hit Jazzer's SSRF guard before loopback authorization, and one exposed that IEC-104 requires STARTDT before sending I-format ASDUs.

The 1,800-second network formal run completed 1,801 seconds with fuzzer exit 0: 45,341 executions, 269 new units, 808 MiB peak RSS, 45,340 accepted connections, and 7,064 decoded ASDU callbacks. It also logged 175 uncaught asynchronous listener `NullPointerException`s at upstream `Connection.java:411` (`aSduListener` was null). These are target findings and must remain visible even though the fuzzer process completed its timer. This is not a no-finding pass. No Jazzer crash artifact was written, and the run process exited cleanly.

Build the network entry with `./build-direct-network.sh` and run `./run-direct-network-smoke.sh OUTDIR SECONDS SEED`. The current host has a JRE but no JDK; the build was verified using the pinned/extracted ECJ 3.39 compiler packages at `network-build/compiler-deps/`.


## Standard entry refresh — 2026-12-10

`./run.sh network-build/results/unified-entry-short-r3-20261210 5 117` exited 0. Jazzer executed 97 units (including the 96 initial corpus inputs); the loopback server accepted 96 connections and decoded 74 ASDUs. This confirms the standardized wrapper reaches the IEC-104 server path. The prior 1,801-second formal campaign and its 175 asynchronous `aSduListener` NPEs remain applicable.

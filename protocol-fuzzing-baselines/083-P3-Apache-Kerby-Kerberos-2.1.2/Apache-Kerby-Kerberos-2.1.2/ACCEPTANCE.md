# Acceptance — Apache Kerby 2.1.2 Kerberos KDC UDP direct drive

## Target and seeds

The accepted direct-drive profile starts the production Kerby 2.1.2 `KdcServer` on a loopback UDP port and sends each Jazzer mutation as a real UDP payload to `KdcUdpTransport`; `DefaultKdcHandler` receives and processes the request. The input payload is capped at the UDP maximum (65,507 bytes). A shared client socket waits up to 5 ms for a KDC response after each request, providing back-pressure. Each formal run begins with the nine preserved upstream/finding DER fixtures; all their hashes are in `results/formal-30m/initial-seeds-SHA256SUMS.txt`.

## Runs

The image compiles Kerby 2.1.2 from the official source archive with JDK 17 and Maven 3.8.7 (the source requires Maven 3.2.0 or later), and runs Jazzer v0.30.0. The accepted direct-path run uses one CPU, a 3 GiB container memory cap, JVM `-Xmx512m` passed through Jazzer's `--jvm_args`, `max_len=65,507`, and `timeout=5` seconds per input. The accepted 60-second direct UDP preflight completed in 61 engine seconds with 196,976 executions, `cov=1,074`, `ft=5,443`, peak RSS 1,033 MiB, 196,975 datagrams sent, and 195,990 replies received; exit 0. The first versions passed `JAVA_TOOL_OPTIONS` to Jazzer's native launcher, which did not enforce the heap cap; those exploratory OOM runs remain under `results/direct-udp-formal-30m-20261209/`, `results/direct-udp-formal-30m-heap1g-20261209/`, and `results/direct-udp-formal-30m-sync5ms-heap512-20261209/` and are excluded from accepted metrics. The OOM artifacts were independently replayed once without recurrence.

The accepted direct UDP formal campaign completed on 2026-12-09 with exit 0 after 1,801 engine seconds: 6,181,044 executions, 1,307 new units, `cov=1,081`, `ft=5,569`, 3,432 executions/s average, and 1,014 MiB peak RSS. The harness sent 6,181,043 UDP datagrams and received 6,154,623 KDC replies. No crash, timeout, OOM, or sanitizer artifact was produced. The fresh-process direct UDP corpus replay exited 0 after two engine seconds: 601 executions including initialization, `cov=931`, `ft=3,562`, 600 datagrams, and 502 replies. Logs and all corpus/artifact files are under `results/direct-udp-formal-30m-jvm512-20261209/` and `results/direct-udp-corpus-replay-20261209/`.

## Findings and limits

Five unfiltered parser failures from the historical component harness remain preserved under `results/findings/`: one empty-input `NullPointerException`, three `GeneralizedTime` format exceptions, and one malformed AS-REQ that triggers `ArrayIndexOutOfBoundsException` in `Asn1Flags.value2Flags`. The accepted direct UDP campaign does not filter those parser exceptions in its harness; no failure artifact occurred in that separate timed path. Its scope covers loopback KDC UDP receive, request decoding/dispatch, and generated replies. It does not claim full client authentication, ticket issuance, or TCP transport coverage.

The separate historical parser-only harness filters only the above documented findings and counts them. Its formal counts were `empty=1`, `generalized_time_format=146,623`, and `asn1_flags_index=314,960`; those metrics are not blended with the accepted UDP listener results. Any other runtime exception in that historical harness remains fail-fast.

The historical parser-only campaign and its earlier diagnostics remain under `results/formal-30m/` and `results/diagnostics/`; they are not used as evidence for the new UDP listener path. The initial UDP attempts and their OOM inputs are separately retained as diagnostics and excluded from accepted metrics. The accepted formal run used the explicit Jazzer JVM heap cap and synchronous request/reply back-pressure.

**Direct UDP benchmark status: passed.** The historical component parser campaign is separately bounded by its five preserved findings and explicit counters. The exact accepted image cleanup status is recorded in `results/direct-udp-build-cleanup.json` after the numbered package is produced.

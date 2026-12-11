# Acceptance: wolfSSL TLS 5.9.4

## Loopback TLS service path (2026-12-07)

`fuzz/direct_tls_server.c` is built as a separate ordinary wolfSSL 5.9.4 TLS 1.2 server bound only to `127.0.0.1`. `fuzz/direct_tls_fuzz.py` mutates captured ClientHello records and sends them over TCP into the server's `wolfSSL_accept()` path. The entry also completes a normal TLS 1.2 handshake before mutation. The standalone service has no sanitizer or coverage instrumentation; keep those claims with the existing in-process libFuzzer profile below.

Reproduce with `fuzz/build_direct_server.sh EMPTY_ASCII_BUILD_DIRECTORY` and `fuzz/run_direct_tls.sh OUTPUT_DIRECTORY [FUZZ_SECONDS]`. The entry saves handshake details, client counts, and server connection/handshake/rejection counts, and stops the child process after the run.

Corrected five-second short check: valid TLS 1.2 handshake (`ECDHE-RSA-AES256-GCM-SHA384`); 1,875 mutated TCP requests, 1,692 complete TLS records returned (1,681 handshake records and 11 alerts), 0 timeouts, 0 connection errors. Server counters including the separate valid handshake: 1,876 connections, 1 completed handshake, 1,875 rejected or incomplete mutated sessions; normal exit. Evidence: `results/direct-tls-preflight-5s-r2-20261207/`.

The first short attempt exposed `SIGPIPE` termination when a client closed during a malformed handshake. The server now ignores `SIGPIPE`; the failed attempt is preserved under `results/direct-tls-preflight-5s-20261207/`, and the corrected run confirms continued service and clean shutdown. A 30-minute service-path run is required because the 1,801-second formal campaign below exercised only the in-process memory-callback harness.

The direct 30-minute service-path run completed on 2026-12-08 in `results/direct-tls-formal-30m-20261208/`. Over 1,800 seconds the driver sent 1,058,976 mutated ClientHello requests and received 947,586 complete TLS records: 941,285 handshake records and 6,301 alerts. There were 0 timeouts and 0 connection errors. A separate valid TLS 1.2 handshake negotiated `ECDHE-RSA-AES256-GCM-SHA384`. Server final counters were 1,058,977 connections (including that valid handshake), 1 completed valid handshake, and 1,058,976 rejected or incomplete mutated sessions. The service remained alive for the run and exited normally during cleanup. This standalone service path has no sanitizer or coverage instrumentation; the in-process results below remain a separate profile.

The final wrapper recheck additionally validates server exit status and the presence of both handshake and mutation evidence. It passed in five seconds: 2,624 requests, 2,365 complete TLS records (2,354 handshake records, 11 alerts), 0 timeouts and 0 connection errors; the independent valid TLS 1.2 handshake completed. Evidence: `results/direct-tls-preflight-5s-final-r2-20261207/`.

## Target

Clang 21 libFuzzer with ASan/UBSan calls wolfSSL `wolfSSL_accept()` on a fresh in-process server SSL object using a memory receive callback. The context loads wolfSSL's bundled 2048-bit RSA test certificate/key. Three TLS 1.2 ClientHello records are the initial inputs. This covers an in-process TLS handshake parser path, not a listener or full network server.

## Formal Run

Command: `./fuzz/tls_server_fuzzer -max_total_time=1800 -max_len=65535 -print_final_stats=1 results/formal/corpus`

- Elapsed: 1,801 seconds
- Executions: 214,868 (119 exec/s)
- libFuzzer feedback: `cov=11780`, `ft=20630`
- New units: 835
- Final corpus: 594 files on disk; replay initialized 596 executions
- Peak RSS: 430 MiB
- Exit: 0
- ASan/UBSan findings: none observed

An earlier target attempt without a configured test certificate is preserved in `results/formal/attempt-01-no-certificate.log` and `attempt-01-corpus/`. Its 60-second preflight held at `cov=1921` and added no units. Adding the upstream RSA test certificate/key reached `cov=9969` in the corrected 30-second preflight and enabled deeper certificate and handshake paths.

## Replay And Smoke

The corrected initial seed replay completed all three seeds. The final corpus replay completed 596 executions with no sanitizer report. The separate three-seed post-run smoke completed exactly 100 executions; it added 41 units to its temporary smoke corpus and found no sanitizer report.

## Source And Cleanup

The wolfSSL 5.9.4 source ZIP SHA-256 matches the official checksum recorded in the source lock. Docker was unavailable; no image was created for this target.


## Package-level entry check (2026-12-11)

`./run.sh OUTDIR DURATION_SECONDS SEED` builds the ordinary service into a temporary ASCII path when required, verifies a real TLS 1.2 handshake, then runs the existing ClientHello TCP mutator with the requested seed. The 2-second check completed 1,273 requests, 1,150 complete TLS records (1,144 handshake records and 6 alerts), 0 timeouts and 0 connection errors. A valid TLS 1.2 handshake negotiated `ECDHE-RSA-AES256-GCM-SHA384`. Build and request counters are in `results/unified-entry-short-20261211/campaign/`. The existing 1,800-second service formal remains applicable.

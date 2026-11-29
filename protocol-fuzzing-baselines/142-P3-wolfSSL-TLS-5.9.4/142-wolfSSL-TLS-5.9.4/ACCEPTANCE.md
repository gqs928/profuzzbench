# Acceptance: wolfSSL TLS 5.9.4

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

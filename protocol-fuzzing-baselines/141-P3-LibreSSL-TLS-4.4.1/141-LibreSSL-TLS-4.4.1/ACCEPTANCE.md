# Acceptance: LibreSSL TLS 4.4.1

## Target

Clang 21 libFuzzer with ASan/UBSan drives `SSL_do_handshake()` on a fresh LibreSSL server-side `SSL` object backed by an input memory BIO and output memory BIO. Three captured TLS 1.2 ClientHello records seed the target. This covers in-process TLS handshake processing and does not include a network listener, peer authentication completion, or a full server session.

## Formal Run

Command: `./fuzz/tls_server_fuzzer -max_total_time=1800 -max_len=65535 -print_final_stats=1 results/formal/corpus`

- Elapsed: 1,801 seconds
- Executions: 9,384,750 (5,210 exec/s)
- libFuzzer feedback: `cov=5660`, `ft=10634`
- New units: 1,341
- Final corpus: 427 files on disk; libFuzzer replay initialized 429 executions
- Peak RSS: 470 MiB
- Exit: 0
- ASan/UBSan findings: none observed

## Replay And Smoke

The final corpus replay used `-runs=0`, completed 429 executions, and found no sanitizer errors. The independent post-run smoke used three initial seeds and exactly `-runs=100`; it completed 100 executions, added eight units to its temporary smoke corpus, and found no sanitizer errors.

The initial seed replay completed all three files with no sanitizer findings. The formal run and all replay logs are included under `results/`.

## Source

The source archive hash matches the official GitHub release digest. The detached PGP signature is preserved but could not be verified because the signing key was unavailable locally. Docker was unavailable; no image was created for this target.

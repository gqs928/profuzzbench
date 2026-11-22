# uWebSockets v20.81.0 benchmark acceptance

## Target and inputs

- Implementation: upstream uWebSockets release `v20.81.0`, tag commit `045bbc11ef4f3ec933c112579d3e8922302a798b`, and pinned uSockets submodule commit `86097c490263ab662d62e8e7b541390bdec7d149`. Both source archives and hashes are recorded in `source-lock.json`.
- Target: upstream `fuzzing/WebSocket.cpp` calls `WebSocketProtocol::consume()` in-process with AddressSanitizer and libFuzzer. It does not start a socket, parse HTTP Upgrade, or run application callbacks.
- Input encoding: the upstream `helpers.h::makeChunked()` consumes one-byte chunk-length markers from each fuzz input; the following bytes are the parser input. The 12 deterministic RFC 6455 frame streams use a fixed mask key and record both encoded-input and decoded-parser-payload SHA-256 values. The 13th seed is an unmodified upstream regression from seed-corpus commit `69f5fd36c102f0a7d527049983c0e2b2a822c23d`, SHA-256 `70966c97f30c95675b2311d54899950e1825768448f6944046d3f04831d8f670`.
- Scope: client masking, text/binary/control opcodes, fragmentation, extended lengths, invalid reserved fields, and truncated frames at the parser boundary. HTTP handshake, network service behavior, extension negotiation, TLS, and application callbacks are excluded. `cov` and `ft` are libFuzzer feedback counters/features, not source-line coverage.

## Accepted result

Only `results/formal-30m-clean/` is accepted. It began with exactly 13 verified seeds and completed the requested 1,800-second libFuzzer campaign; the final log says `Done 517733331 runs in 1801 second(s)`. The runner exited 0 and produced `ACCEPTANCE.txt`. Final counters were 517,733,331 executions, 15,083 new units, `cov=153`, `ft=1092`, 287,469 executions/second, and 757 MiB peak RSS. No ASan report or crash artifact was recorded.

A separate post-run smoke completed 1,000 runs with exit 0. Independent libFuzzer merge/replay processed all 607 campaign corpus files with exit 0 and retained 520 inputs, covering 154 edges and 1,093 features in the merged replay. Formal-run and merge counters are reported separately. The preflight was 60 seconds with exactly 13 manifest-verified seeds, 16,364,799 executions, 7,079 new units, 593 MiB peak RSS, exit 0, and no sanitizer report.

## Excluded attempts and fixes

`results/preflight-60s/` and `results/formal-30m-detached/` are diagnostic-only. The former completed 60 seconds and exited 0 but began with 90 inputs because the earlier smoke mutated the seed directory. The latter was deliberately interrupted after about 159 seconds when the same 90-file seed mismatch was detected; it exited 72, recorded 26,009,334 executions, and is not included in the accepted result. Its exact 90 initial input files are retained with hashes. Build and corpus issues, their fixes, and the clean retry rationale are in `BUILD-DIAGNOSTICS.md`.

## Build environment and cleanup

The build image was Ubuntu 26.04, `linux/amd64`, tag `uwebsockets-benchmark:20.81.0`, image ID `sha256:9e1e59169df76de6c563e7b59d34376d359c234aeccfb025c0b5e1fe2f6f03fb`. The installed Debian package versions are recorded in `results/formal-30m-clean/container-packages.tsv`; the APT repository was not snapshot-pinned, so these records identify this image but do not guarantee a bit-for-bit rebuild from today's package index. Container and image cleanup evidence is in `results/formal-30m-clean/container-cleanup.txt`.

The protocol ZIP contains the locked source archives, adapted build and seed scripts, both source and parser-byte seed hashes, exact tested binary, accepted result, excluded diagnostics, and replay logs. Automation-framework experience is recorded only in the central `基准化经验库.md`.

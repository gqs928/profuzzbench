# Acceptance record — 129 gRPC-Go HTTP/2

## Direct path

Fuzz bytes are mapped to a valid metadata name/value pair, HPACK-encoded into HTTP/2 HEADERS, sent over loopback TCP, decoded at the receiving peer, and passed to gRPC-Go 1.85.0's `decodeMetadataHeader`, `decodeTimeout`, and `decodeGrpcMessage`. Each fuzz case waits for a target RST_STREAM response before returning.

## Short check

PASS. The independent probe completed 1 TCP connection, 118 client bytes, 2 HTTP/2 frames, 9 parser-helper calls, and 0 socket errors. The 10-second fuzz check processed all 34 packaged baseline inputs, then completed 5,107 executions and found 15 new interesting inputs; exit code 0. The run requested seed is metadata only because Go's native fuzz runner has no RNG-seed option.

## Formal run

The prior parser-only formal run remains preserved under `results/legacy-inprocess-parser-only-1801s`: 1,801 seconds, 2,204,179 executions, and 200/200 parser corpus replays. It was not reused as evidence for this network path because it did not send HTTP/2 frames over TCP.

`direct-tcp-30m-20261207-run1` stopped after 110 seconds and 108,408 executions when the Go build cache exhausted the root filesystem. It is preserved as an incomplete attempt and does not count as acceptance.

`direct-tcp-30m-20261207-run2` completed the requested 1,800 seconds: 1,800.963 seconds, 7,786,847 executions, 197 new interesting inputs, exit 0. The run exported 212 generated inputs; combined with the 34 packaged baseline inputs, the final corpus contains 246 cases.

The final-corpus replay passed against the target package: 246 files, 246 TCP connections, 90,622 client bytes, 492 HTTP/2 frames, 2,214 target parser-helper calls, and 0 socket errors. The replay log reports the test as executed and passing (not “no tests to run”); its coverage profile reports 2.0% of transport-package statements. The independent probe and replay both confirm the loopback HTTP/2 route.

The earlier automated replay attempt in run2 initially reported “no tests to run” because the corpus replay test file had not been copied into the target source tree. That invalid attempt is superseded by the explicit passing replay recorded in `direct-tcp-corpus-replay-exit-code.txt`, `coverage-replay.log`, and `coverage.out`.

The run2 fuzz log has exit code 0 and no panic, crash, timeout, or sanitizer diagnostic. The initial 110-second run1 remains preserved as `INCOMPLETE` and is not counted as acceptance.

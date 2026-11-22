# Modbus/TCP baseline acceptance (#109–110)

## Required evidence

- Verify current upstream release identity and exact source hashes for each implementation.
- Build AFLNet with the custom MODBUS parser and pass its MBAP framing/response-state parser test, including the zero-byte input case.
- Validate the deterministic seed corpus and exercise FC03 reads, FC06 writes, and illegal-function exceptions against the real server.
- Complete each requested 1,800-second campaign sequentially, retaining the measured mutation duration, shutdown time, fuzzer exit code, and per-test reset latency.
- Replay every queue and crash sample with a fresh target process, classify sanitizer reports and target exits, repeat protocol smoke checks, and verify the listener closes.
- Package the seed corpus and evidence, update the last two matrix columns and the aggregate automation experience library, then remove the temporary image and build cache.

## Interpretation and limits

Both profiles test Modbus/TCP only. AFLNet uses black-box response-state feedback; target source coverage is not claimed for either target. The libmodbus build instruments the upstream library and its included server harness with ASan/UBSan. The modbus-tk profile tests the pure-Python upstream server implementation without Python source instrumentation. Both services are loopback-only inside a network-isolated container.

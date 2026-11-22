# Locked inputs for the PyModbus 3.16.2 Modbus/TCP baseline

The target source archive is generated from the official `pymodbus-dev/pymodbus` release tag `v3.16.2` at commit `21842b1eb2d3d2790d55bfbb8862b1003697488a`. Its archive hash is listed in `SHA256SUMS`.

The AFLNet parser is based on ProFuzzBench snapshot commit `0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732`. The included patch series adds MBAP framing and response-function/exception feedback, testcase cleanup-status reporting, safe dumb-mode termination and an explicit mutation-start marker. The parser and its regression test are included and checked by the Docker build.

The pinned PyModbus source is unmodified. The benchmark-specific server wrapper uses the public `StartAsyncTcpServer`, `SimDevice`, and `SimData` interfaces.

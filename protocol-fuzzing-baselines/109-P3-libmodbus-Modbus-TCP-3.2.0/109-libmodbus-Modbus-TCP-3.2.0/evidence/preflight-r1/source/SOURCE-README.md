# Locked sources for Modbus/TCP baselines #109 and #110

The custom AFLNet adapter parses Modbus/TCP MBAP length framing and response function/exception states. Its source and tests are included here; the patch adds the `MODBUS` parser selector to the ProFuzzBench AFLNet snapshot commit `0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732`.

Target #109 builds the official libmodbus v3.2.0 release tag and captures its exact Git commit and source archive. Target #110 installs the official modbus-tk 1.1.5 source distribution from PyPI. The Docker build verifies SHA-256 `77a72a3ad9d5d32a1d2110bc04216680ca57d7522912e0f271e9bf5f1b701b36` before extracting it.

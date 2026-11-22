# Pinned upstream source

- Project: MZ Automation lib60870-C
- Release: v2.4.1 (GitHub marks this release as latest at verification time)
- Tag commit: `7a388e3e133999e1ca77ba7521d55d074b7cd2bc`
- Archive: official GitHub codeload archive for `refs/tags/v2.4.1`
- SHA-256: `d5708b9885c2c068ac9d9bae4696a624bd1d1d6645a1b1a9261c00274bc36c3a`

The repository has a CMake test suite but no upstream libFuzzer/AFL fuzz entry point or versioned fuzz corpus. This benchmark therefore adds a small in-process driver around the public `CS101_ASDU_createFromBuffer` and `CS101_ASDU_getElement` APIs. The input is one IEC 60870-5-104 ASDU byte string. It does not model TCP, APCI framing, connection setup, or an end-to-end master/outstation session.

The input seed set is generated from this pinned release's `getElementDataSize` dispatch and the default application-layer widths used in its own tests. Cause-of-transmission values are selected by message family; payloads are deterministic patterns for parser reachability and are not claimed to be fully semantically valid application transactions. The corpus is synthetic and is not represented as vendor or field-captured traffic.

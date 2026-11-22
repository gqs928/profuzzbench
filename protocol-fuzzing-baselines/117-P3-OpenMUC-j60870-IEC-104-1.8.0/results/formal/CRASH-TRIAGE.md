# Finding triage — j60870 1.8.0

- **Jazzer dedup token:** `8e25a6e8ef3ed547`
- **Raw candidate:** `artifacts/crash-6f6a0b8203d6c550caebbf83f4349c08de78ffcd` (15 bytes; SHA-256 `d34a679a43ad3586fc5121e65d2c26a8f047bf9db6e9c0e8f82d62b69c0d1df2`). An identical copy is `triage-reproducer/C_RD_NA_1.bin`.
- **Input:** `68 0d 00 00 00 00 66 01 05 00 01 00 01 00 00`. The APDU is I-format; its ASDU is TypeID 102 (`C_RD_NA_1`, Read command), VSQ=1, COT=5, common address 1, IOA 1, with no information-element payload.
- **Exception:** `IllegalArgumentException: ASDU with SQ=0 must contain exactly one information element set per information object. Invalid number of sets at informationObjects[0]: 0` from `ASdu.validateNonSequenceInformationObjects` (`ASdu.java:537`) during `ASdu.decode`.
- **Reproduction:** the same SHA-256 was observed in the initial-seed replay, the Jazzer preflight, and the 1,801-second formal run. A fresh uninstrumented JVM replay of `triage-reproducer/C_RD_NA_1.bin` reproduced the same exception (1/1).
- **Source analysis:** in this pinned source, `InformationObject.decode` handles `C_RD_NA_1` with an empty information-element array, while `ASdu` validation requires one element set for every non-sequence information object. The library's own `Connection.readCommand` builds `C_RD_NA_1` from `new InformationObject(informationObjectAddress)`, which is consistent with the empty-element representation. This points to an internal mismatch in the decode/validation path. No claim about security impact is made here.
- **Classification:** reproducible target exception; not a timeout or infrastructure failure. The fuzz target does not catch or ignore it. One unique stack trace was reported; no second exception type was found in the fixed-time run.

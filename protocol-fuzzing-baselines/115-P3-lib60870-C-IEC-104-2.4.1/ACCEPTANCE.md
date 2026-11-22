# Acceptance — lib60870-C 2.4.1

- **Target:** in-process IEC 60870-5-104 ASDU parser and information-object decoder (`CS101_ASDU_createFromBuffer` / `CS101_ASDU_getElement`). TCP, APCI, and full client/server behavior are outside this profile.
- **Source:** official release v2.4.1; archive SHA-256 is recorded in `source/SHA256SUMS`.
- **Engine:** Clang libFuzzer with ASan and UBSan. The `function` UBSan check is disabled only for upstream `cs101_information_objects.c` because the release dispatches type-erased destructor callbacks through incompatible function-pointer casts; the other UBSan checks, ASan, and coverage instrumentation remain enabled. The reason and failed preflight evidence are documented in `results/PREFLIGHT-ATTEMPTS.md`.
- **Initial corpus:** 83/83 seeds replayed successfully.
- **Formal campaign:** 2026-11-21 01:26:23.348968–01:56:24.620047 UTC; measured duration 1,801.271039 seconds; exit code 0; 291,503,895 executions (161,856 average executions/second); peak RSS 592 MiB.
- **Coverage feedback:** libFuzzer reported 3,520 counters and 17,403 feature values; final corpus 762 files / approximately 63 KiB, with 4,573 new units added.
- **Final corpus replay:** 784/784 inputs passed; replay exit code 0.
- **Findings:** no crash artifacts and no ASan/UBSan diagnostics in the accepted run.
- **Earlier interrupted attempt:** a separate formal attempt was interrupted before its 30-minute gate. It is retained under `results/formal-attempt-01-incomplete/` for transparency and is not included in this acceptance; the campaign above is the completed acceptance run.

The campaign result is a reproducible baseline for this parser scope, not evidence of complete IEC 104 protocol or semantic coverage.

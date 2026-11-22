# Acceptance — lib60870.NET 2.3.0

- **Release:** official v2.3.0, commit `4ad2923db5c780d669766a1fcdf42e477f093fec`; release page and source archive SHA-256 are in `source/UPSTREAM.txt` and `source/SHA256SUMS`.
- **Scope:** public ASDU constructor plus `GetElement` information-object decoding, in process. No TCP/APCI session, TLS, or serial/link-layer coverage.
- **Build/runtime:** the harness targets .NET 8.0. The upstream archive contains .NET 8 and .NET Standard project variants with the same 64 C# compile items; this build uses the canonical library project metadata targeting `netstandard2.0` and `System.IO.Ports` 6.0.0 under the .NET 8 SDK/runtime. The target source is the pinned v2.3.0 source. The effective metadata is documented in `results/build/BUILD-ATTEMPTS.md`.
- **Fuzzer:** AFL++ with SharpFuzz IL instrumentation on `lib60870.dll`; the harness launcher remains uninstrumented. The managed runner uses SharpFuzz's out-of-process entry point and `AFL_SKIP_BIN_CHECK=1`. This managed profile does not claim native ASan/UBSan coverage.
- **Initial corpus:** 81 deterministic synthetic ASDU seeds; 81/81 replayed (79 decoded, 2 expected rejected inputs).
- **Formal:** 2026-11-21 02:10:47.497232865–02:40:47.658693587 UTC; measured wrapper duration 1,800.161292 seconds; AFL++ exit 0; 48,693,310 executions, 27,051.78 average executions/second, 42 cycles, 1.93% AFL++ bitmap coverage, 99.76% reported stability.
- **Final queue replay:** 898/898 replayed; 155 decoded, 743 expected parser rejections; replay exit 0.
- **Findings:** AFL++ saved one `sig:02` (SIGINT) candidate and no timeouts/hangs. The candidate was retained. The uninstrumented parser replay returned normally as a rejection, and a separate one-second AFL++ run using that input completed its initial calibration with zero crashes/timeouts. This remains a non-reproduced process-level candidate, not a confirmed parser defect; see `results/formal/CRASH-TRIAGE.md`.

The result is a baseline for the v2.3.0 ASDU parser scope. `bitmap` is AFL++ instrumentation feedback, not source line coverage.

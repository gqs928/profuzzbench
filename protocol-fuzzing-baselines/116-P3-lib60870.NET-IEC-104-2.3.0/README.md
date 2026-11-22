# lib60870.NET IEC 60870-5-104 ASDU benchmark

This profile targets upstream lib60870.NET v2.3.0, the latest stable release verified for this run. The .NET 8 harness exercises the public ASDU constructor and decodes each declared information object with `GetElement`; it does not start a TCP server and does not cover APCI sequence handling, sessions, TLS, or the serial/link layer. The pinned archive contains separate `net8.0` and `netstandard2.0` project files with the same 64 source compile items. This build uses the official library project metadata (`netstandard2.0`, `System.IO.Ports` 6.0.0) under the .NET 8 SDK/runtime; the selected ASDU parser sources are identical in both project variants.

The release contains no upstream fuzz target or seed corpus. The 81 deterministic seeds are generated from the release's `TypeID` enumeration and the `ASDU.GetElement` parser layouts: one one-object input for each parser-supported TypeID, an explicit input for enumerated type 127 that follows the unsupported-type rejection path, selected two-element sequence inputs, and the F_SG_NA_1 file-segment LOS boundaries 0, 1, and 236 (the maximum under the default 249-byte ASDU). The corpus is synthetic parser-driving data, not captured network traffic. `seeds/generate_seeds.py` and `seeds/SEED-MANIFEST.tsv` make its provenance and hashes reproducible.

The fuzzing target uses SharpFuzz IL instrumentation with AFL++ feedback coverage and SharpFuzz's out-of-process runner. `AFL_SKIP_BIN_CHECK=1` is needed because AFL++ launches the managed target through `dotnet`, whose host executable is not itself AFL-instrumented. A separate uninstrumented publish output handles deterministic seed and queue replay. Only `ASDUParsingException` is handled as an expected malformed-input rejection. Other exceptions remain reportable crashes. The .NET runtime is managed code, so this profile reports the exception/crash evidence and does not claim native ASan/UBSan coverage.

## Reproduce

```sh
./run.sh build
./run.sh preflight
./run.sh formal
./run.sh cleanup
```

The preflight replays every initial seed and runs a 60-second smoke campaign. The formal campaign replays the initial corpus, runs a single-core 1,800-second AFL++ campaign, hashes the final queue, and replays all final queue entries. Logs, AFL++ statistics, corpus manifests, timing, and replay summaries are saved under `results/`. The task image, SDK base tag, dangling images, and build cache are removed after testing and before the protocol ZIP is created.

## Formal result

The accepted campaign ran for 1,800.161292 measured seconds and completed 48,693,310 executions (AFL++ exit 0). All 81 initial seeds and all 898 final queue entries replayed successfully. AFL++ reported 1.93% bitmap feedback, 99.76% stability, one SIGINT crash candidate, and no timeouts. The candidate did not reproduce in a direct parser replay or a separate one-second AFL++ run; it remains preserved and unconfirmed in `results/formal/CRASH-TRIAGE.md`. See `ACCEPTANCE.md` for the effective .NET target-framework and finding details.

# lib60870-C IEC 60870-5-104 ASDU benchmark

This profile targets the latest stable upstream release verified for this task, lib60870-C v2.4.1. Its release notes call out ASDU object-length validation and an out-of-bounds-read fix for S_IT_TC_1 (type 41), so the harness drives both the buffer parser and object decoder, with type 41 represented in the seed set. The variable-length F_SG_NA_1 file-segment decoder is separately seeded at LOS 0, 1 and 236, plus undersized and inconsistent-length boundaries. It builds the pinned release's static library and a Clang libFuzzer/ASan/UBSan driver that passes one ASDU byte string to the public `CS101_ASDU_createFromBuffer` and `CS101_ASDU_getElement` APIs.

This is an in-process **ASDU parser** benchmark. It does not exercise TCP, IEC 104 APCI framing, or a full master/outstation interaction. Upstream has no fuzz entry point or seed corpus in this release. The included 83 deterministic seeds are generated from the exact release's fixed-width ASDU parser table and the test suite's default app-layer settings (COT=2 bytes, CA=2 bytes, IOA=3 bytes): 67 fixed-width type cases, four two-object/sequence cases, six variable-length F_SG_NA_1 boundary cases, and six parser-negative cases. Cause-of-transmission values are selected by message family (spontaneous measurement, initialization, activation, read, or file transfer). Payload bytes are deterministic parser-driving patterns; they are synthetic, not captured traffic, and the corpus does not claim full semantic validity for every file-transfer or command field.

The upstream release's type-erased `InformationObject` virtual table casts each concrete destructor to a common callback type. UBSan's indirect function-type check rejects the resulting dispatch, including on normal decoded objects. The profile excludes only that `function` check for `cs101_information_objects.c`; all other UBSan checks, ASan, and libFuzzer coverage instrumentation remain enabled. The failed initial seed replay and the exclusion are recorded in `results/PREFLIGHT-ATTEMPTS.md` and `results/build/build-lock.txt`.

## Reproduce

Requirements: Docker with permission to build/run images. The base image is pinned by digest in `Dockerfile`; the upstream source archive is included and checked by SHA-256.

```sh
./run.sh build
./run.sh preflight
./run.sh formal
./run.sh cleanup
```

`preflight` runs all seeds once and a 60-second smoke campaign. `formal` runs all seeds once, a 1,800-second single-core campaign, then replays every file in the final queue once. Each campaign writes logs, exit codes, timing, corpus manifests, and replay summaries under `results/`. The image is removed by `cleanup` after the result package is created.

The source archive and the generated `seeds/seed-corpus` are included so the build and seed provenance remain reviewable without network access.

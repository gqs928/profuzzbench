# OpenDaylight NETCONF v12.0.2 acceptance

## Locked target

- Upstream tag `v12.0.2`, commit `9aca3db3bf775a95af9e96eb58f790f9b7f06651`; archive SHA-256 is recorded in `source-lock.json`.
- Target is upstream `protocol/netconf-codec`: EOM framing, chunked framing, and XML message decoding in a fresh Netty `EmbeddedChannel` per input, with 17-byte input fragments.
- Four base:1.0/base:1.1 hello and rpc-reply seeds each decoded one complete NETCONF message before fuzzing.
- SSH transport, device negotiation, and session lifecycle are outside scope.

## Build and runtime

- Maven 3.9.12 reactor build of `bnd-parent`, `netconf-api`, and `netconf-codec`: `BUILD SUCCESS`.
- Build ran on Debian OpenJDK 21.0.13.0.3+1-1; checksummed package files and the local extraction workaround are retained outside the deliverable tree. The runtime is not installed system-wide.
- Jazzer 0.30.0. Netty's unsafe allocator was disabled with `-Dio.netty.noUnsafe=true` because Jazzer's UnsafeSanitizer conflicts with Netty's shaded JCTools queue during initialization.
- Expected malformed-XML `[Fatal Error]` stderr lines were filtered from console logs and counted separately; other Jazzer output and errors remain in the logs.

## Results

- Formal run: 1,801 seconds, exit 0, 4,465,836 executions, 571 new units, `cov=153`, `ft=751`, peak RSS 1,068 MiB; no target crash or hang.
- Final on-disk formal corpus: 685 files. The formal engine's feedback corpus counter is 145; these are different counters and are reported separately.
- Full corpus replay: exit 0, 686 executions, `cov=153`, `ft=751`, zero new units, no crash or hang. The engine's in-memory feedback corpus counter was 143; all physical corpus inputs were replayed.
- Seed smoke: 100 executions, exit 0, no crash or hang.
- Filtered XML diagnostics: 63,892,395 during formal fuzzing, 6,266 during replay, and 32 during smoke. These are malformed-input parser diagnostics, not target failures.
- A preflight on the default Netty unsafe queue exposed a Jazzer instrumentation initialization exception before decoder execution. The accepted runs used the compatibility setting above; the preflight failure is preserved under `results/preflight-20261128/artifacts/`.

## Evidence

Build, formal, replay, smoke, and preflight logs are retained under `results/`. The formal and replay corpora are preserved as distinct directories. Upstream source and tool archives, harness, seeds, and run scripts are included in the independent delivery ZIP.

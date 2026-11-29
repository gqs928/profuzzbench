# FreeRDP RDP baseline profile

The pinned FreeRDP 3.33.1 source includes the upstream `TestFuzzCoreClient.c` fuzzer. It feeds client-side RDP core, fast-path, update, security, and MCS parsing paths in process. It does not represent a live server connection or end-to-end desktop session.

Version, upstream commit, and archive hashes are recorded in `source-lock.json`. The tag source tree and local codeload archive are in `source/FreeRDP-3.33.1/` and `source/FreeRDP-3.33.1.tar.gz`. The codeload archive hash is distinct from the hash of the official release archive.

The fuzzer is built by the upstream CMake test target `TestFuzzCoreClient` with `BUILD_FUZZERS=ON`. The local build and dependency sysroot under `work/` are excluded from the delivery archive. The benchmark used a narrow local harness fix so `rdpClientContext` is initialized at the correct size; the diff is preserved in `fuzz/freerdp-context-size.patch` and the vendored release source remains unchanged.

The formal run completed in 1,801 seconds. The accepted final corpus, full replay, and 100-run smoke all exited 0; measured results and exact scope are recorded in `ACCEPTANCE.md`.

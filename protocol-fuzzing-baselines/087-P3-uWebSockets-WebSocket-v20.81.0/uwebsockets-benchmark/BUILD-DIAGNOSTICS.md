# Build and corpus diagnostics

The first build invocation stopped because `build.sh` copied the upstream harness into a local `harness/` directory that didn't exist. The script now creates that directory.

The next compile found that upstream `fuzzing/helpers.h` uses `uint8_t` without including its defining standard header. The target source itself was not edited; the build command now passes `-include cstdint`. The final compiler output is saved under `results/formal-30m-clean/build-evidence/`.

Seed review found that upstream `helpers.h::makeChunked()` consumes a one-byte chunk-length marker before passing following bytes to the WebSocket parser. The first local generator wrote raw RFC 6455 frame bytes directly and therefore did not preserve the intended first frame byte at the parser boundary. `prepare-seeds.py` now encodes the marker format and `seeds-manifest.json` records both encoded-input and decoded-parser-payload hashes. Round-trip verification passed for all 12 generated frame streams; the 13th seed is the unmodified upstream regression input.

The initial build smoke used the canonical `seeds/` directory as its writable libFuzzer corpus and added 77 mutations there. This polluted a later preflight and a formal attempt, which were both excluded and are preserved in `results/`. `build.sh` now uses `build/smoke-corpus/`, the generator removes undeclared stale files, and `run-benchmark.sh` verifies the exact manifest file set and every seed hash before copying. The accepted preflight and formal run both report exactly 13 initial seed files.

# Preflight and build diagnostics

- The first container build reached compilation but failed because the locked Asio archive has an extra `asio/` directory below its archive root. The include path was corrected to that archive layout. The repeat build completed all 226 compilation/link steps.
- The first 60-second preflight had 93/93 initial seeds pass and the fuzzer exited 0 after 490,195 executions. The queue grew beyond the 93 source seeds. A first queue replay filter looked only for `.raw` files and therefore missed libFuzzer's hash-named discoveries; the gate was corrected to scan every regular file and rerun against the complete 1,107-file queue. All 1,107 replayed with exit 0 and no sanitizer report.
- The replay correction changed only the profile-side verification script, not the source, fuzzer binary, flags, or 60-second campaign. The formal run uses the corrected image and the same all-files final-queue gate.

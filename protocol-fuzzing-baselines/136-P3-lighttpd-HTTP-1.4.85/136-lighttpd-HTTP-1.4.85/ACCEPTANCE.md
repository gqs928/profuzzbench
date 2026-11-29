# Acceptance: lighttpd HTTP/1.4.85

- **Source:** official lighttpd 1.4.85 release archive; SHA-256 `18de51b393bac4a6827879e1a7ff377c169e414bae92cd245091d80fc2601d13`.
- **Target and scope:** upstream in-process HTTP request parser fuzz target. This is not a listener, TCP session, or end-to-end server benchmark.
- **Tooling:** Clang 21, libFuzzer, AddressSanitizer, and UndefinedBehaviorSanitizer; build and Meson configuration evidence is in `results/build.log` and `results/meson-configure.log`.
- **Formal run:** 1,802 seconds; 94,812,045 executions; 52,614 executions/second; final `cov=1585`, `ft=6686`; peak RSS 367 MiB. Evidence: `results/formal/run.log`.
- **Corpus and smoke:** final corpus replay processed 1,407 files in 1,408 executions. The corrected post-run smoke used the 25 initial seeds and completed exactly 100 runs; evidence is `results/smoke-100-post-seeds.log`. Initial seed replay and the earlier full-corpus replay log are also retained under `results/`.
- **Findings:** no crash artifact or ASan/UBSan report in the formal run, replay, or post-run smoke.
- **Containers/images:** no container or image was created; Docker daemon was unavailable.

The numbers describe this in-process target and are not directly comparable to full-server throughput.

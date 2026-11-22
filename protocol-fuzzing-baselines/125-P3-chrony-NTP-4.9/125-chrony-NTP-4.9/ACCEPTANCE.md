# chrony 4.9 / NTP parser baseline acceptance

- Source: official chrony 4.9 release tarball, SHA-256 `4924c6f530105bcd5b9e9e33c48a2ae1bfd889222c8480bc41601110efc864d0`; detached signature verified with the project-linked key. Key trust certification is not asserted.
- Target: upstream static `parse_packet()` in `ntp_core.c`, with `ntp_ext.c` providing extension-field parsing. The harness includes the original translation unit as chrony's unit test does; it does not fuzz UDP I/O, peer/session state, NTS cryptography, or clock discipline.
- Formal run: 1,801 seconds, 703,989,302 executions, average 390,888 executions/s, `cov=170`, `ft=435`, peak RSS 472 MiB. Fuzzer exit 0; ASan/UBSan findings 0; artifact files 0.
- Replay: fresh-process libFuzzer replay found 110 non-empty files, completed 111 runs, exit 0. The package corpus directory contains 111 files because the zero-byte seed is retained but ignored by libFuzzer.
- Independent packet classification: 111 files; 46 accepted, 65 rejected, 0 outside harness bound, 0 infrastructure errors. Accept/reject describes this parser seam only, not end-to-end NTP communication.
- Target function coverage: `parse_packet()` 127 regions / 17 missed / 86.61%; 68 lines / 11 missed / 83.82%; 88 branches / 2 missed / 97.73%. The all-source denominator for `ntp_core.c` includes unrelated chronyd code, so compare the function-level report rather than treating whole-file coverage as parser coverage.
- Build: the initial isolated translation-unit link failed on chronyd support symbols. The final build follows the upstream unit-test linkage pattern and links the other configured chronyd objects while excluding `main.o` and standalone `ntp_core.o`; details and both build logs are retained.

Run parameters, fuzzer logs, toolchain lock, LLVM profiles/reports, corpus hashes, preflight evidence, and source signature materials are included alongside this report.

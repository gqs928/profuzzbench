# CRASH-001: UBSan null dereference during Diameter dictionary lookup

- Target: Open5GS v2.8.0 S6a Diameter parser profile, with its pinned freeDiameter r1.5.0 dependency.
- Status: reproducible in the parser harness; do not interpret this as a confirmed remotely exploitable vulnerability.
- Input: `ubsan-null-vendor-lookup.diam` (260 bytes), SHA-256 `7c8ba04036315647e948ab62d4a94a51a9c9b6c3b69493d749b600f10f11a662`.
- Detection: instrumented preflight stopped at 8,415 executions, 1.17 seconds wall time, with libFuzzer coverage feedback `cov=1047`, `ft=3240`; 21 initial corpus files were loaded and 62 new units were found before the crash.
- Diagnostic: UndefinedBehaviorSanitizer reports member access through a null `struct dict_object` at `subprojects/freeDiameter/libfdproto/dictionary.c:685`, in the `VENDOR_OF_AVP` branch of `search_vendor`, reached through `fd_msg_parse_dict`.
- Independent replay: a fresh replay process exited 134 with the same UBSan report. The full reproduction output is `results/crash-reproduction.log` (SHA-256 `ac23a1b559288eaec76244c0118f293de9dbb04c0e1f62ddca9e3dedf5862b8e`); its recorded exit code is 134.
- The reproducer is stored separately from the initial seed corpus so normal seed replay remains a clean check. Preserve the upstream behavior and report this finding; do not silently patch the target to remove it.

Formal campaign: requested 1,800 seconds; libFuzzer recorded 1,805 seconds and 33,740,823 executions (`cov=3327`, `ft=5252`, final corpus 192). It recorded 517 crash events and wrote 484 distinct crash-input files. Every diagnostic in the formal log points to the same UBSan site above; no OOM or timeout was reported. The run used single-worker `-fork=1 -ignore_crashes=1` to continue after this known crash, so libFuzzer/container exit 77 is finding evidence, not a clean-pass code.

Final-corpus replay: all 192 entries were replayed in a fresh process; replay exit code 0, with 24 framing rejects, 52 dictionary-accepted messages, and 116 dictionary rejects. The separate reproducer remains independently confirmed with exit 134.

Baseline conclusion: the requested-duration campaign completed, but this is not a clean baseline because it contains a reproducible UBSan finding. Do not interpret the finding as a confirmed remotely exploitable vulnerability; preserve the upstream behavior and report it without silently patching the target.

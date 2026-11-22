# Incomplete uWebSockets formal attempt — wrong initial corpus

This attempt is excluded from acceptance. The run log says `seed_count=90`, while the pinned `seeds-manifest.json` defines only 13 protocol seeds. The extra 77 files were libFuzzer-generated smoke outputs that had leaked into the canonical `seeds/` directory because the 1,000-run build smoke used that directory as its writable corpus. The 90 exact files present at formal start are preserved in `seed-corpus-at-start/` with SHA-256 values.

The detached run was intentionally interrupted by SIGINT after approximately 159 seconds when the corpus mismatch was detected. Its fuzzer exit code is 72; it recorded 26,009,334 executions, 8,350 new units, and 749 MiB peak RSS before interruption. No crash artifact was recorded before stopping. These partial metrics are diagnostic only.

The preceding 60-second preflight also loaded 90 files and is excluded as a valid preflight despite exit 0. `build.sh` now runs smoke against `build/smoke-corpus/`; the seed generator removes undeclared stale files and the formal runner verifies/copies only the exact files and hashes listed in `seeds-manifest.json`. A clean preflight and clean formal run must be used for acceptance.

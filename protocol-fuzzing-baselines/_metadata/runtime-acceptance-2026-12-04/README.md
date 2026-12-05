# Runtime acceptance supplement — 2026-12-04

This directory contains the acceptance report, its SHA-256 file, and the complete run-entry supplement ZIP. The ZIP preserves the original support evidence and the supplemental OpenBGPD entry. The OpenBGPD entry point files are also merged into the numbered package directory.

The report records PASS for entries 27–37, 39–44, and 175 (18 of 19 entries). Entry 38 remains FAIL under the zero-crash requirement.

- [Runtime acceptance report](./RUNTIME-ACCEPTANCE-2026-12-04.md)
- [Complete evidence and run-entry ZIP](./RUN_ENTRY_SUPPLEMENT_2026-12-04.zip)
- [ZIP SHA-256](./RUN_ENTRY_SUPPLEMENT_2026-12-04.zip.sha256)

The numbered package directories for PASS entries 27–37 and 39–44 now include their verified runner/build updates. Missing `run.sh` entry points and the deterministic AFLNet seed patch are included where required, and each existing package checksum manifest was refreshed. Entry 38 remains recorded as FAIL.

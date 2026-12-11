# Unified run entry — 170

`./run.sh OUTDIR DURATION_SECONDS SEED` runs this package's in-process client/parser fuzzer. It copies only `*.bin` seed files to `OUTDIR/corpus` and records the command settings, log, process status, and artifacts under `OUTDIR`.

Target scope: libcurl LDAP Bind and SearchResult client profile with loopback peer; system OpenLDAP runtime is not instrumented.

Build the target with `./fuzz/build.sh` if the packaged executable is absent or stale. The source revision and host dependencies are pinned or described in the package metadata. These profiles do not use Docker. Existing formal-run status and limitations remain in `ACCEPTANCE.md`.

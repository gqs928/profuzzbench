# Unified run entry — 185

`./run.sh OUTDIR DURATION_SECONDS SEED` runs the in-process Kazoo ZooKeeper client decoder profile and stores logs, status, corpus, and artifacts under `OUTDIR`. It copies the package's initial binary corpus before fuzzing.

Build with `./build.sh`. The script extracts the locked Kazoo 2.11.0 archive and installs pinned Atheris 3.1.0 for CPython 3.13. `ATHERIS_WHEEL_DIR` can point at a local wheel cache; otherwise pip resolves the pinned binary wheel. This profile excludes a live ZooKeeper server, session lifecycle, TLS, and network transport. Existing formal evidence remains in `ACCEPTANCE.md`.

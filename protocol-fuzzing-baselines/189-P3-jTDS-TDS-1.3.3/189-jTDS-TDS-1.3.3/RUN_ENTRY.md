# Unified run entry — 189

`./run.sh OUTDIR DURATION_SECONDS SEED` runs the jTDS 1.3.3 in-process TDS response and token parser under Jazzer 0.30.0. It copies the initial byte seeds and records the parameters, log, status, and artifacts beneath `OUTDIR`.

Build with `./build.sh`. The script verifies the bundled Jazzer 0.30.0, Eclipse Compiler for Java 3.46.100, and the jTDS-declared optional jCIFS 1.3.17 jars, extracts the locked jTDS source archive, and compiles the upstream sources with the local fuzz harness. OpenJDK 11 or newer is required. This profile excludes a live SQL Server, login/session state, TLS, and network transport. Existing acceptance evidence remains in `ACCEPTANCE.md`.

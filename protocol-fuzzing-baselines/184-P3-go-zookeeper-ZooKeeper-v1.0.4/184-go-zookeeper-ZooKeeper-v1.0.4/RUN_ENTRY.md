# Unified run entry — 184

`./run.sh OUTDIR DURATION_SECONDS SEED` delegates to the package's Go fuzz campaign with the requested duration and output location. It records parameters, the fuzzer log, persisted corpus, fuzz cache, and process exit code under `OUTDIR`.

Target scope: the Go native fuzzer for the go-zookeeper Jute reply decoder. Go exposes no external random seed flag; the requested seed is recorded only and does not control mutation order.

Build the pinned source/harness with `./build.sh` when `build/source` is absent. Go version and source archive requirements are recorded in `README.md` and `ACCEPTANCE.md`. This is a parser profile without a live ZooKeeper session.

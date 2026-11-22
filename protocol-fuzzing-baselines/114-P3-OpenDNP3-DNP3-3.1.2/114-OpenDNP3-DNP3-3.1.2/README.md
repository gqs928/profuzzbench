# OpenDNP3 3.1.2 DNP3 outstation fuzz baseline

This profile uses the latest release marked by the archived upstream project, OpenDNP3 3.1.2. It builds the release's own `tests/fuzz/fuzzoutstation.cpp` entry point with LLVM libFuzzer, AddressSanitizer, and UndefinedBehaviorSanitizer. The campaign feeds one raw DNP3 link-layer byte stream to a fresh in-process outstation test object per iteration. It does not start a TCP listener and does not measure a complete master/outstation TCP session.

The 93 seeds are copied byte-for-byte from `tests/fuzz/corpus` in the same source release. The manifest records each source hash and output hash. There are no synthesized captures or CRC/address rewrites in this profile; keeping the upstream corpus intact matches the official harness, which consumes one arbitrary byte stream per fuzz iteration.

## Run

```sh
./run.sh build
./run.sh preflight
./run.sh formal
```

The preflight campaign runs for 60 seconds. The formal campaign runs for 1,800 seconds with a five-second per-input timeout, 2 GiB libFuzzer RSS limit, one CPU, a 4 GiB container memory limit, and no network. Each run first replays every initial seed using the same upstream entry point, then fuzzes, then replays the final queue. Timing, logs, command line, per-seed results, and gate status are stored under `results/`.

After the result package and checksums are finalized, remove the temporary benchmark image and unused build cache with:

```sh
./run.sh cleanup
```

The version-pinned source and build dependency archives are under `source/`; official seeds are under `seeds/source-corpus/`. The shared automation-framework experience library is maintained separately and is not included in this protocol package.

## Completed result — 2026-11-20

The 60-second preflight completed with 490,195 executions, exit 0, and 93/93 initial-seed plus 1,107/1,107 complete queue replays. The formal run recorded **1,805.107973 measured seconds** around libFuzzer; the fuzzer itself reported 11,913,764 runs in 1,801 seconds, 6,615 average exec/s, `cov=7786`, `ft=28998`, 3,266 corpus items and 473 MiB peak RSS, exit 0. All 93 initial seeds and all 3,392 final queue files replayed with status `ok`. No crash artifacts or ASan/UBSan reports were found. These are in-process libFuzzer feedback and replay results; they do not represent TCP or full-session coverage.

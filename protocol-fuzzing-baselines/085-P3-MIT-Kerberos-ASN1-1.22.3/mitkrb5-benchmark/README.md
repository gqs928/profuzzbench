# MIT Kerberos V5 1.22.3 — ASN.1 request parser baseline

This profile benchmarks MIT's upstream `src/tests/fuzzing/fuzz_asn.c` harness with libFuzzer and AddressSanitizer. The harness calls `decode_krb5_as_req()` and `decode_krb5_tgs_req()` alongside the other MIT Kerberos ASN.1 decoders. The target is therefore the in-process ASN.1 decoding surface; it does not start a KDC, configure a realm, or claim network-service coverage.

MIT listed 1.22.3 as its current release on 2026-11-16. The source archive and detached signature are included and locked in `source-lock.json`; the PGP signature was checked against the full fingerprint published by MIT. The original source corpus is copied byte-for-byte from `src/tests/fuzzing/fuzz_asn_seed_corpus/`. In particular, files named `encode_krb5_as_req_*` and `encode_krb5_tgs_req_*` are upstream encoder vectors consumed by the decoder-oriented harness; they are not represented as complete client/server exchanges.

Build in the provided Ubuntu 26.04 image:

```bash
docker build -t mitkrb5-benchmark:1.22.3 .
docker run --rm -v "$PWD:/work/mitkrb5-benchmark" -w /work/mitkrb5-benchmark \
  mitkrb5-benchmark:1.22.3 bash build.sh
docker run --rm -v "$PWD:/work/mitkrb5-benchmark" -w /work/mitkrb5-benchmark \
  mitkrb5-benchmark:1.22.3 bash run-benchmark.sh 1800 formal-30m
```

After build, the build script runs a one-input smoke. For a separate short campaign or 30-minute formal campaign, use:

```bash
./run-benchmark.sh 60 smoke
./run-benchmark.sh 1800 formal-30m
```

`fuzz_asn` uses libFuzzer counters (`cov`, `ft`, executions, corpus units), not source line coverage. KDC readiness, listener checks, AFLNet stability/bitmap, and network queue replay are not applicable to this parser-only target. Original seeds remain under `seeds/`; each run works on a copy under `results/<run>/corpus/`.

The framework lessons from this implementation are recorded only in the central `基准化经验库.md`, not duplicated in this protocol package.

## Standard run entry

Build the fuzzer with `./build.sh`, then use `./run.sh OUTDIR DURATION_SECONDS SEED`. For example: `./run.sh ./results/run-30m 1800 1`. The seed is passed to libFuzzer; the target remains the in-process Kerberos ASN.1 codec.

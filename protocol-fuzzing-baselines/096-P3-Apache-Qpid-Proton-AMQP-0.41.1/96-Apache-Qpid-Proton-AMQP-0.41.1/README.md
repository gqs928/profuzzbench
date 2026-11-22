# Apache Qpid Proton AMQP 1.0 benchmark

The target is the C implementation in Apache Qpid Proton **0.41.1**, the current stable release at the 2026-11-17 verification date. Its source comes from the [official Apache release archive](https://archive.apache.org/dist/qpid/proton/0.41.1/qpid-proton-0.41.1.tar.gz), SHA-512 checked against the [official release page](https://qpid.apache.org/releases/qpid-proton-0.41.1/). The harness is Proton's own c/tests/fuzz/fuzz-connection-driver.c; it feeds input bytes into Proton's connection driver as peer-side AMQP 1.0 wire data. The library is built with AddressSanitizer and LLVM libFuzzer instrumentation. This is a library-level, file-input campaign, not a live broker/server test.

make-seeds.py deterministically constructs eight AMQP wire transcripts using the framing and performative encoding in the [OASIS AMQP 1.0 transport specification](https://docs.oasis-open.org/amqp/core/v1.0/os/amqp-core-transport-v1.0-os.html): protocol header, Open options, Begin, Attach, Flow, Transfer with Data, and a message containing multiple sections. The files are binary transcripts, not command strings. The attach name and sender role mirror the receiver created by the upstream harness. Each seed is replayed by the same instrumented upstream target before fuzzing; the original seed files and their hashes remain immutable while a copied corpus is mutated.

Build and run one 30-minute campaign from this directory:

```sh
python3 make-seeds.py
(cd seeds && sha256sum -c SHA256SUMS)
mkdir -p results
docker build -t qpid-proton-amqp-benchmark:0.41.1 .
docker run --rm --network none --cpus=1 --memory=4g --memory-swap=4g \
  -v "$PWD/results:/results" qpid-proton-amqp-benchmark:0.41.1 \
  /results/qpid-proton-96-formal 1800
```

The run stores the build lock, preflight replay, libFuzzer log/artifacts, final corpus, and post-campaign replay. Coverage in libFuzzer's log is instrumented feature coverage and is not source-line coverage. Framework lessons belong in the central `deliverables/12-protocol-baselines-2026-11-03-framework/基准化经验库.md`, not in this protocol package.

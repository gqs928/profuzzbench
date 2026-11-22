# LibVNCServer RFB parser baseline — 0.9.15

This profile builds and runs the upstream `test/fuzz_server.c` target from the
official [`LibVNCServer-0.9.15` source release](https://github.com/LibVNC/libvncserver/releases)
with libFuzzer and AddressSanitizer.
It is an in-process RFB server-state-machine harness: no VNC listener,
handshake service, or client application is started. Seeds are single client
byte streams following RFB 3.3/3.7/3.8, with valid message shapes and explicit
truncation boundaries; `seeds/SHA256SUMS` fixes the initial set.

Build and run from this directory:

```sh
docker build -t libvncserver-benchmark:0.9.15 .
docker run --rm --network none -v "$PWD/results:/work/results" libvncserver-benchmark:0.9.15 \
  -lc 'bash /work/run.sh /work/results/libvncserver-30m 1800'
```

Before the formal campaign, the runner launches the upstream harness once for
each of the 12 manifest-listed seeds and saves a per-seed preflight report. It
then preserves the libFuzzer log and artifacts, performs corpus merge, and runs
a 1,000-run post-smoke. `cov`/`ft` are libFuzzer counters, not source
line-coverage percentages. Framework experience is maintained only in the
central `基准化经验库.md`.

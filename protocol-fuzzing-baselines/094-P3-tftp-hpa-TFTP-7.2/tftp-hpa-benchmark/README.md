# tftp-hpa TFTP baseline — 7.2

This profile exercises tftp-hpa 7.2's standalone TFTP server over UDP/69 with
AFLNet. The source archive is made from the official upstream tag
[`tftp-hpa-7.2`](https://kernel.googlesource.com/pub/scm/network/tftp/tftp-hpa.git/%2B/refs/tags/tftp-hpa-7.2)
(commit `af23362c585b4904e51354d1e3faacc01ee85296`); the commit and archive
digest are recorded under `source/`. AFLNet is extended with a UDP
backend and RFC 1350 TFTP response states. Every testcase is one UDP datagram;
the adapter accepts replies from the server-selected transfer-ID port.

The initial seeds cover RRQ/WRQ, DATA/ACK/ERROR/OACK, option negotiation, and
malformed or truncated packet boundaries. `seeds/SHA256SUMS` is the allowlist.
The service runs on container loopback with `--network none`.

Build and run from this directory:

```sh
docker build -t tftp-hpa-tftp-benchmark:7.2 .
docker run --rm --network none -v "$PWD/results:/work/results" \
  tftp-hpa-tftp-benchmark:7.2 \
  -lc 'bash /work/run.sh /work/results/tftp-hpa-30m 1800s'
```

The runner performs an RRQ readiness check, sends each fixed seed datagram to
the real UDP service, runs a 30-minute fuzz campaign, replays the resulting
queue, performs a post-run RRQ smoke, and checks seed integrity. `bitmap_cvg` is
AFLNet helper feedback, not source-code coverage. Framework experience is
maintained only in the central `基准化经验库.md`.

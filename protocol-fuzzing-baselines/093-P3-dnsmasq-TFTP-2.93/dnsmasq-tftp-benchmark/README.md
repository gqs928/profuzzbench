# dnsmasq TFTP baseline — 2.93

This profile exercises dnsmasq's TFTP server over UDP/69 with AFLNet. The
campaign target is dnsmasq 2.93, the current stable release identified by the
[official upstream release index](https://thekelleys.org.uk/dnsmasq/), built
from its official release archive and instrumented with AFLNet's compiler.
RFC 1350 packet opcodes and TFTP response
states are used as feedback; each testcase is one UDP datagram. The service is
loopback-only inside a `--network none` container. `--tftp-single-port` keeps
dnsmasq replies on the well-known port so AFLNet can associate each one-packet
input with its response.

The initial seeds cover RRQ/WRQ, DATA/ACK/ERROR/OACK, option negotiation, and
malformed or truncated packet boundaries. `seeds/SHA256SUMS` is the allowlist.
The UDP adapter patch and parser tests are included in `source/` and `tests/`.

Build and run from this directory:

```sh
docker build -t dnsmasq-tftp-benchmark:2.93 .
docker run --rm --network none -v "$PWD/results:/work/results" \
  dnsmasq-tftp-benchmark:2.93 \
  -lc 'bash /work/run.sh /work/results/dnsmasq-tftp-30m 1800s'
```

The runner performs an RRQ readiness check, sends each fixed seed datagram to
the real UDP service, runs a 30-minute fuzz campaign, replays the resulting
queue, performs a post-run RRQ smoke, and checks seed integrity. `bitmap_cvg` is
AFLNet helper feedback, not source-code coverage. Framework experience is
maintained only in the central `基准化经验库.md`.

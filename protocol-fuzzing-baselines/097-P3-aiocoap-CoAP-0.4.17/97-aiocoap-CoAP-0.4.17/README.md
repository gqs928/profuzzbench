# #97 aiocoap CoAP fuzz baseline

Target: aiocoap 0.4.17, the latest stable PyPI release at the 2026-11-17 baseline check. The target calls the upstream `aiocoap.Message.decode(bytes)` parser, instrumented with Atheris 3.1.0 and its libFuzzer backend. Scope is CoAP datagram parsing. The selected entry point does not exercise RFC 8323 CoAP-over-TCP/TLS framing or full client/server exchanges.

The Docker build pins Ubuntu 24.04 by digest, validates the PyPI sdist and CPython 3.12 wheels against their published SHA-256 hashes, and records the Python package inventory. The eight seeds are generated from CoAP message/option framing rules and carry a per-file SHA256SUMS manifest; they are not packet captures. Replay imports the target once and calls it on each corpus file with an individual timeout and exception record, avoiding repeated Atheris/Python startup for a large corpus.

The campaign runs in a 4 GiB container and sets libFuzzer's separate RSS watchdog to 3,500 MiB. The default libFuzzer watchdog is 2,048 MiB; attempt 2 hit that internal threshold after 1,130.862 seconds while the container still had memory headroom, so that attempt is retained as an incomplete diagnostic and is not counted as the formal baseline.

Build and run after preparing the profile:

```sh
docker build -t aiocoap-coap-benchmark:0.4.17 .
docker run --rm --network none --cpus=1 --memory=4g --memory-swap=4g \
  -v "$PWD/results:/results" aiocoap-coap-benchmark:0.4.17 \
  /results/aiocoap-97-formal 1800
```

For a short preflight, pass a distinct results directory and duration (for example `/results/aiocoap-97-preflight 60`). Keep that output separate from the formal campaign. Formal counters, scope limits, seed replay, findings and cleanup evidence belong in the acceptance report.

The accepted formal run completed in 1,821.890 measured seconds (1,817 libFuzzer seconds), with 4,902,548 executions and 2,061 MiB peak RSS. Four slow-unit candidates were emitted; all four passed five timed replays each, with no repeatable slow path. See [`ACCEPTANCE.md`](ACCEPTANCE.md) and `results/aiocoap-97-formal/` for the complete evidence. Automation-framework lessons from this case are recorded only in the central `基准化经验库.md`, not copied into the protocol package.

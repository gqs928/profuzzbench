# GNU Inetutils Telnet server baseline — 2.8

This profile exercises the GNU Inetutils 2.8 `telnetd` through its real `inetd`
TCP listener at `127.0.0.1:2323`. The login handler is a small local echo stub;
the benchmark covers Telnet negotiation, subnegotiation, line input, and server
response behavior, not system authentication or a production shell.

Version 2.8 is the stable release announced by GNU on 2026-04-29. The selected
full release archive includes generated build files needed by the target; the
smaller `inetutils-v2.8-src` git archive is preserved separately under
`diagnostics/source-selection/`. Source hashes and GPG verification caveats
are in `source/`.

The fuzzer is AFLNet commit `0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732`,
compiled with instrumentation. `source/aflnet-telnet.patch` adds Telnet request
framing and response states. Its parser test includes a regression case for a
truncated response ending in a lone IAC byte (`0xff`), which must always advance
the parser. The fixed, hand-built initial corpus has eight `.bin` seeds; their
manifest is the input allowlist. The campaign runs in a container with
`--network none` and uses loopback only.

To rebuild and run a new 30-minute campaign from this directory:

```sh
docker build -t inetutils-telnet-benchmark:2.8 .
mkdir -p results/new-run
docker run --rm --network none -v "$PWD/results:/work/results" \
  inetutils-telnet-benchmark:2.8 \
  -lc 'bash /work/run.sh /work/results/new-run 1800s'
```

To replay the resulting AFLNet queue in a fresh isolated listener:

```sh
docker run --rm --network none -v "$PWD/results:/work/results" \
  inetutils-telnet-benchmark:2.8 \
  -lc 'python3 /work/replay.py /work/results/new-run/aflnet-out/queue \
    --output /work/results/new-run/queue-replay.json'
```

See `ACCEPTANCE.md` for the accepted run, excluded diagnostic attempt, smoke,
queue replay, exact image/container cleanup, and the limits on AFLNet metrics.
Automation-framework experience is maintained only in the central
`基准化经验库.md`; this protocol ZIP does not include a per-protocol experience
entry.

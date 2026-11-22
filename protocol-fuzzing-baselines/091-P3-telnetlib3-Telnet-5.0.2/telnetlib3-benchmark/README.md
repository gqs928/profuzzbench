# telnetlib3 Telnet protocol baseline — 5.0.2

This profile feeds Telnet byte streams to the real `telnetlib3.server.TelnetServer`
protocol using an in-memory asyncio transport and Atheris 3.1.0. It exercises
the library's Telnet parser and option/subnegotiation state machine; it does not
start a TCP listener or test a shell/application callback. The CPython ABI and
wheel hashes are pinned in `source/SOURCE-SHA256SUMS`.

The nine initial seeds cover negotiation options, terminal type, environment,
charset/compression commands, escaped IAC/text, and truncated control sequences.
The exact set is fixed by `seeds/SHA256SUMS`.

An initial in-process run found and reproduced a timeout in the MSDP table
parser (`mud._parse_table`) from a 48-byte input; the excluded run and sample
are preserved in `results/telnetlib3-91-formal/`. The accepted runner uses
libFuzzer's experimental fork mode with `-ignore_timeouts=1` so it can isolate
and move past timed-out inputs. It leaves crash and OOM ignoring disabled, and
adds the virtual environment's site-packages to `PYTHONPATH` for the forked
child. See the [LLVM libFuzzer fork-mode documentation](https://llvm.org/docs/LibFuzzer.html).

Build and run from this directory:

```sh
docker build -t telnetlib3-benchmark:5.0.2 .
docker run --rm --network none -v "$PWD/results:/work/results" telnetlib3-benchmark:5.0.2 \
  -lc 'bash /work/run.sh /work/results/telnetlib3-30m 1800'
```

`run.sh` records a 30-minute Atheris campaign, merges corpus inputs in a
separate directory, replays 1,000 inputs in fork mode, and reruns seed checks.
The accepted run and each saved timeout testcase are evaluated in
`results/telnetlib3-91-formal-fork/ACCEPTANCE.md`. Timeout artifacts, crashes,
and OOMs are tracked separately. `cov` and `ft` are libFuzzer instrumentation
counters, not source line coverage.
Automation-framework experience belongs only in the central
`基准化经验库.md`, not in this profile.

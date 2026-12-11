# Python websockets 17.4 — frame parser baseline

This profile pins the PyPI source distribution `websockets==17.4` and fuzzes its `websockets.frames.Frame.parse(mask=True)` server-side frame parser with Atheris 3.1.0. Atheris instruments the Python package and uses its libFuzzer-based coverage-guided engine; expected protocol rejections (`ProtocolError`, `PayloadTooBig`, and truncated-input `EOFError`) are treated as normal parse outcomes.

Build and validate a 1,000-input smoke in the provided Ubuntu 26.04/Python 3.14 image, then run the formal campaign:

```sh
docker build -t python-websockets-benchmark:17.4 .
docker run --rm -v "$PWD:/work/python-websockets-benchmark" -w /work/python-websockets-benchmark \
  python-websockets-benchmark:17.4 bash build.sh
docker run --rm -v "$PWD:/work/python-websockets-benchmark" -w /work/python-websockets-benchmark \
  python-websockets-benchmark:17.4 bash run-benchmark.sh 1800 formal-30m
```

The valid seeds are produced by the exact target version's `Frame.serialize(mask=True)` with a fixed masking key so the bytes are stable. Additional raw inputs cover control/data opcodes, fragmentation, 16/64-bit lengths, unmasked clients, reserved fields and truncated headers. The manifest contains each seed's SHA-256. The target parses frames only; connection-level handshake, extension negotiation, TLS, and message assembly across frames are outside this profile. `cov` / `ft` are Atheris Python instrumentation features, not line-coverage percentages.

See [ACCEPTANCE.md](ACCEPTANCE.md) for the completed 1,801-second campaign, validated merge/replay and cleanup record. After the campaign, run `bash post-run-validation.sh formal-30m` in the same pinned image; it verifies merge subprocess execution and refuses zero-output or failed merges.

Framework experience is recorded only in the central `基准化经验库.md`.

## Standard run entry

Build and run the existing smoke with `./build.sh`, then use `./run.sh OUTDIR DURATION_SECONDS SEED`. For example: `./run.sh ./results/run-30m 1800 1`. The seed is passed to Atheris/libFuzzer; the target remains the in-process frame parser.

## Loopback TCP direct-drive profile

`build-direct-network.sh` prepares the pinned Python 3.14.10 runtime packages, websockets 17.4 source, and Atheris 3.1.0 wheel without installing packages system-wide. `run-direct-network-smoke.sh OUTDIR SECONDS SEED` starts the actual websockets server on `127.0.0.1`, sends each fuzz input as raw RFC 6455 frame bytes after a real HTTP Upgrade, and records server Upgrade, message, and close callbacks. This profile complements the in-process `Frame.parse()` campaign. Atheris reports its runtime sanitizer-hook availability in the run log; those messages are retained verbatim.

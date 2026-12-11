# ncclient NETCONF 0.7.1

This profile connects the production `ncclient` client over loopback TCP to an in-process Paramiko SSH server. The peer negotiates SSH, accepts `none` authentication, opens the NETCONF subsystem, exchanges base:1.0 hello messages, reads an RPC, and returns each fuzzed response body inside a correctly framed `rpc-reply`. Atheris therefore drives input through a real SSH subsystem and ncclient session/RPC response parser.

Run `./run.sh OUTDIR DURATION_SECONDS SEED`. Install pinned Python dependencies from `requirements.txt` in a virtual environment and set `ATHERIS_PYTHON=/path/to/venv/bin/python` as needed. The pinned PyPI wheel is included and locked by SHA-256.

The direct path short check, formal campaign, replay, scope limits, expected malformed-input errors, and mock-peer teardown diagnostics are recorded in `ACCEPTANCE.md`. A formal run recorded 116 Paramiko `EOFError` teardown tracebacks during mock-peer cleanup; these are harness peer diagnostics, not target crash artifacts. A prior parser-only campaign is retained as separate evidence.

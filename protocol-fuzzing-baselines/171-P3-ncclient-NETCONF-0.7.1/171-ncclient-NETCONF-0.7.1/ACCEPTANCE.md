# Acceptance: ncclient NETCONF 0.7.1

The official PyPI source distribution and Atheris 3.1.0 wheel hashes are recorded in `source-lock.json`. The run used CPython 3.13.14, lxml 6.1.0, and Paramiko 4.0.0. Atheris instruments Python code; this profile did not use ASan or UBSan, and the lxml C parser internals are outside the instrumented coverage boundary.

The 20-second reachability preflight completed 727,281 executions and exited 0. The formal Atheris campaign completed 1,801 seconds, 20,735,714 executions, and 681 added corpus units; final engine feedback was `cov=36` / `ft=260`, peak RSS was 66 MiB, and exit code was 0. No crash or timeout was reported. Atheris emitted a custom-loader compatibility warning for `importlib.metadata`; target instrumentation and the full campaign continued normally.

The frozen final directory contains 86 files. Replay completed 87 executions (including initialization) with exit 0 and no new units. The separate 100-run smoke completed with exit 0 and 58 MiB peak RSS. The Atheris engine corpus counter (`70`) and physical directory count (`86`) are both retained because they measure different things.

The harness feeds ncclient's `DefaultXMLParser` in 17-byte fragments for NETCONF base:1.0 and base:1.1, then calls ncclient `parse_root` and `to_ele` on dispatched messages. It creates a fresh parser/session stub for each input. SSH transport, capability negotiation, live device RPC/session lifecycle, and cross-input state are out of scope.

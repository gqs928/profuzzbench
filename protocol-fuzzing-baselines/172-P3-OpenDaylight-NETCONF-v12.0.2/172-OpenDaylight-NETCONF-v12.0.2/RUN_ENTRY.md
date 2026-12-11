# Unified run entry — 172

Invoke `./run.sh OUTDIR DURATION_SECONDS SEED` from the extracted target profile, or set `RUN_ENTRY_TARGET_ROOT` to its root. The wrapper uses the existing OpenDaylight NETCONF codec build, Jazzer binary, seeds, and instrumentation profile. Run `./build.sh` first when build outputs are absent.

This profile directly fuzzes NETCONF codec framing and XML decoding with framed NETCONF message bytes entering `netconf-codec`. It covers codec parsing, not a remote SSH/device session or device-specific behavior. Existing 1,801-second formal codec campaign and corpus replay remain applicable to this codec target path; the 2026-12-05 3-second wrapper check was an entry smoke, not a new formal run.

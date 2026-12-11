# 190 Tedious TDS parser 20.4.3

Recovered package for the in-process TDS response token parser profile. The harness calls Tedious' production `lib/token/stream-parser.js` on input bytes. It does not establish a SQL Server connection or fuzz TDS packet framing/login state.

Run `./build.sh`, then `./run.sh OUTDIR DURATION_SECONDS SEED`. Setup needs Node.js 22+, pnpm 11+, and network access for locked dependencies on the first install. See `ACCEPTANCE.md` for recovered historical evidence and the new short-check finding.

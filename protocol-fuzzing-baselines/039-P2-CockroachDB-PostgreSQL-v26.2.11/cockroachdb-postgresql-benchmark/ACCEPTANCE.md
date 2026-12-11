# CockroachDB v26.2.11 PostgreSQL-wire acceptance record

- Official target: `cockroachdb/cockroach:v26.2.11`, OCI index digest `sha256:811e5001de2f003ca4539b03853d98e1fd79f70bf929393b17a645673f8d5f47`.
- Formal AFLNet duration: **1,801 active seconds** (requested 1,800), exit status 0.
- Results: 3,441 executions, 36 total response-state paths (27 discovered paths), 100% stability, 0 crash candidates, 11 AFLNet hang candidates. `bitmap_cvg=0%` is not source coverage because this is a black-box network-state run.
- Queue replay: 36/36 inputs connected, no replay socket errors, 596 backend frames, 67 ReadyForQuery messages, 19 SQL error responses, 3 peer resets and 18 idle read timeouts.
- Hang triage: all 11 saved hang candidates closed with a PostgreSQL-wire connection reset on isolated replay; the official server remained running, and a fresh `SELECT 1` smoke test then completed with one row, no SQL error, and ReadyForQuery. These are protocol-level connection closes / incomplete or malformed requests, not confirmed server crashes or persistent hangs.
- Corpus note: the seed generator placed `manifest.json` inside `seeds/`, so AFLNet imported one metadata file as an additional malformed input (9 initial files: 8 wire seeds plus metadata). This did not alter the eight valid protocol seeds; the unexpected close was observed during replay. The other four profiles in this batch keep corpus metadata outside the AFLNet seed directory.

The listener binds to loopback only. The single-node cluster uses the vendor's insecure test mode, so it is intended only for this local isolated benchmark.

## Exact-image recheck on 2026-12-04

The locked OCI index digest was retrieved through `dockerproxy.net` and verified as `sha256:811e5001de2f003ca4539b03853d98e1fd79f70bf929393b17a645673f8d5f47`. This host does not expose the x86-64-v3 CPU features expected by the image's glibc. The unchanged `/cockroach/cockroach` binary from that image was therefore launched with static QEMU user-mode emulation (`qemu-x86_64 -cpu max -L /`). The reported version and build commit match v26.2.11; the OCI image and target binary were not modified.

All 11 saved `replayable-hangs` candidates were replayed individually against this exact image. Each candidate produced a connection reset; a fresh PostgreSQL-wire `SELECT 1` immediately after each replay returned one row, no error, and `ReadyForQuery`. The CockroachDB process remained running, and a final SQL smoke passed. These are connection-level closes for malformed or incomplete candidate requests, not server crashes or persistent hangs.

The existing formal campaign remains the 1,801-active-second run recorded above. The QEMU exact-image recheck closes the prior runtime replay gap without changing the formal run data. Full replay, SQL smoke, image identity, and cleanup records are stored in `evidence/runtime-acceptance-2026-12-04/39-cockroachdb-qemu-recheck-r1/`.

## Unified host entry check — 2026-12-10

The packaged `./run.sh OUTDIR DURATION_SECONDS SEED` was exercised on this x86-64-v3-limited host using static `qemu-x86_64` user-mode execution of the unchanged, digest-pinned image. PostgreSQL-wire `SELECT 1` returned one row, no errors, and `ReadyForQuery`. AFLNet ran for 21 active seconds, completed 162 executions and 12 response-state paths with 100% stability, 0 crash/hang findings, and exit 0. `bitmap_cvg=0%` is not source coverage. The exact OCI image was removed after the check; evidence is in `results/cockroachdb-pgwire-unified-entrypoint-acceptance-r2/`.

#!/usr/bin/env bash
set -uo pipefail
if [[ $# -ne 3 ]]; then echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 64; fi
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
OUTDIR="$(realpath -m -- "$1")"; DURATION="$2"; SEED="$3"
if [[ ! "$DURATION" =~ ^[1-9][0-9]*$ || ! "$SEED" =~ ^[0-9]+$ ]]; then
  echo "duration must be a positive integer and seed a non-negative integer" >&2; exit 64
fi
FUZZER="$ROOT/fuzz/ssh2_client_tcp_fuzzer"; SEEDS="$ROOT/seeds/initial"
[[ -x "$FUZZER" ]] || { echo "missing $FUZZER; run ./fuzz/build_tcp_fuzzer.sh" >&2; exit 66; }
[[ -d "$SEEDS" ]] || { echo "missing seed corpus $SEEDS" >&2; exit 66; }
mkdir -p "$OUTDIR/corpus" "$OUTDIR/artifacts" || exit 73
STATS_FILE="$OUTDIR/tcp-peer-stats.txt"
: > "$STATS_FILE"
printf 'target=160\nmode=libssh2 client handshake over loopback TCP with per-input SSH server peer\nduration_seconds=%s\nseed=%s\nstarted_utc=%s\nseed_corpus=%s\n' \
  "$DURATION" "$SEED" "$(date -u +%FT%TZ)" "$SEEDS" > "$OUTDIR/run-parameters.txt"
cd "$ROOT" || exit 72
FORK_ARGS=()
if [[ "${SSH2_TCP_FORK:-0}" == 1 ]]; then
  FORK_ARGS=(-fork=1 -ignore_crashes=1 -ignore_timeouts=1)
fi
set +e
SSH2_TCP_STATS_FILE="$STATS_FILE" "$FUZZER" "$OUTDIR/corpus" "$SEEDS" "${FORK_ARGS[@]}" -max_total_time="$DURATION" -seed="$SEED" \
  -timeout=5 -rss_limit_mb=2048 -artifact_prefix="$OUTDIR/artifacts/" \
  -print_final_stats=1 2>&1 | tee "$OUTDIR/run.log"
status=${PIPESTATUS[0]}
printf '%s\n' "$status" > "$OUTDIR/exit-code"
if [[ $status -eq 0 ]]; then
  python3 - "$OUTDIR/run.log" "$STATS_FILE" <<'PY'
import re, sys
text = open(sys.argv[1], encoding="utf-8", errors="replace").read()
totals = [0, 0, 0, 0, 0]
with open(sys.argv[2], encoding="ascii") as stats:
    for line in stats:
        values = [int(value) for value in line.split()]
        if len(values) != 5:
            raise SystemExit(f"invalid peer stats record: {line!r}")
        totals = [a + b for a, b in zip(totals, values)]
inputs, connections, banners, sent, _ = totals
if inputs < 1 or connections != inputs or banners < 1 or sent < inputs:
    raise SystemExit(f"TCP peer did not exchange SSH protocol data for each completed fuzz input: {totals}")
with open(sys.argv[2] + ".summary", "w", encoding="ascii") as out:
    out.write(f"inputs={inputs} connections={connections} client_banners={banners} bytes_sent={sent}\n")
PY
fi
exit "$status"

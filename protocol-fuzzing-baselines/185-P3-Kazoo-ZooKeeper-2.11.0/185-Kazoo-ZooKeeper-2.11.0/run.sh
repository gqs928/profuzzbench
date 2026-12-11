#!/usr/bin/env bash
set -uo pipefail
if [[ $# -ne 3 ]]; then echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 64; fi
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
OUTDIR="$(realpath -m -- "$1")"; DURATION="$2"; SEED="$3"
if [[ ! "$DURATION" =~ ^[1-9][0-9]*$ || ! "$SEED" =~ ^[0-9]+$ ]]; then echo "duration must be a positive integer and seed a non-negative integer" >&2; exit 64; fi
if [[ ! -d "$ROOT/build/source/kazoo" || ! -d "$ROOT/build/atheris" ]]; then echo "run ./build.sh first" >&2; exit 66; fi
mkdir -p "$OUTDIR/corpus" "$OUTDIR/artifacts" || exit 73
cp -- "$ROOT"/seeds/kazoo/* "$OUTDIR/corpus/" || exit 73
printf 'target=185\nmode=Kazoo 2.11.0 in-process ZooKeeper client response/protocol decoders; no network session\nduration_seconds=%s\nseed=%s\nstarted_utc=%s\nseed_count=%s\n' \
  "$DURATION" "$SEED" "$(date -u +%FT%TZ)" "$(find "$ROOT/seeds/kazoo" -type f | wc -l)" > "$OUTDIR/run-parameters.txt"
cd "$ROOT" || exit 72
set +e
PYTHONPATH="$ROOT/build/atheris:$ROOT/build/source" python3.13 "$ROOT/harness/kazoo_fuzz.py" \
  "$OUTDIR/corpus" -max_total_time="$DURATION" -seed="$SEED" -timeout=5 \
  -rss_limit_mb=2048 -artifact_prefix="$OUTDIR/artifacts/" 2>&1 | tee "$OUTDIR/run.log"
status=${PIPESTATUS[0]}
printf '%s\n' "$status" > "$OUTDIR/exit-code"
exit "$status"

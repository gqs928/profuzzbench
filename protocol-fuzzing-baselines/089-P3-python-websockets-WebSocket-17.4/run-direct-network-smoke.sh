#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
cd "$ROOT"
OUT=${1:?usage: ./run-direct-network-smoke.sh OUTDIR [SECONDS] [SEED]}
DURATION=${2:-5}
SEED=${3:-1}
[[ "$DURATION" =~ ^[0-9]+$ && "$SEED" =~ ^[0-9]+$ ]] || { echo 'duration and seed must be integers' >&2; exit 2; }
BUILD="$ROOT/network-build"
PYTHON="$BUILD/python314-root/usr/bin/python3.14"
SITE="$BUILD/site-packages"
SOURCE="$BUILD/websockets-source/src"
[[ -x "$PYTHON" && -f "$SITE/atheris/__init__.py" ]] || { echo 'run ./build-direct-network.sh first' >&2; exit 2; }
[[ ! -e "$OUT" || -z "$(find "$OUT" -mindepth 1 -maxdepth 1 -print -quit)" ]] || {
  echo "output directory must be empty: $OUT" >&2; exit 2;
}
mkdir -p "$OUT/corpus" "$OUT/artifacts"
"$PYTHON" - "$ROOT" "$OUT/corpus" <<'PY'
import hashlib, json, pathlib, shutil, sys
root, out = pathlib.Path(sys.argv[1]), pathlib.Path(sys.argv[2])
entries = json.loads((root/'seeds-manifest.json').read_text())['seeds']
for e in entries:
    p = root/'seeds'/e['file']
    if hashlib.sha256(p.read_bytes()).hexdigest() != e['sha256']:
        raise SystemExit(f'seed hash mismatch: {p.name}')
    shutil.copy2(p, out/p.name)
print(f'verified and copied {len(entries)} pinned WebSocket frame seeds')
PY
printf 'target=Python websockets 17.4 actual WebSocket server\ntransport=loopback TCP\nrequested_seconds=%s\nseed=%s\n' \
  "$DURATION" "$SEED" > "$OUT/run-parameters.txt"
set +e
PYTHONPATH="$SITE:$SOURCE" "$PYTHON" "$ROOT/harness/fuzz_server_network.py" "$OUT/corpus" \
  -seed="$SEED" -max_total_time="$DURATION" -timeout=2 -rss_limit_mb=2048 \
  -print_final_stats=1 -artifact_prefix="$OUT/artifacts/" > "$OUT/run.log" 2>&1
status=$?
set -e
printf '%s\n' "$status" > "$OUT/exit-code"
if [[ "$status" -ne 0 ]]; then exit "$status"; fi
grep -Eq '^DIRECT_PROTOCOL_STATS upgrades=[1-9][0-9]* messages=[1-9][0-9]* closes=[0-9]+$' "$OUT/run.log" || {
  echo 'run did not complete a WebSocket Upgrade and deliver a message to websockets' >&2; exit 70;
}
grep -Eq 'stat::number_of_executed_units: [1-9][0-9]*' "$OUT/run.log" || {
  echo 'fuzzer reported no completed executions' >&2; exit 71;
}
echo 'loopback TCP WebSocket Upgrade and message callbacks observed; Atheris executions completed.'

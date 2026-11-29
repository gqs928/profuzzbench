#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
RUN=${RUN_DIR:-"$ROOT/results/formal-20261128-final"}
DURATION=${DURATION:-1800}
mkdir -p "$RUN"
if [[ -n $(find "$RUN" -mindepth 1 -maxdepth 1 -print -quit) ]]; then
  echo "result directory must be empty: $RUN" >&2
  exit 2
fi
mkdir -p "$RUN/seeds"
cp "$ROOT"/seeds/*.bin "$RUN/seeds/"
export RUN_DIR="$RUN"
bash "$ROOT/start-bird.sh"
cleanup() { bash "$ROOT/stop-bird.sh" || true; }
trap cleanup EXIT
set +e
timeout --signal=INT --kill-after=30s "${DURATION}s" \
  "$ROOT/tools/aflnet/afl-fuzz" -n -d -i "$RUN/seeds" -o "$RUN/fuzz" \
  -x "$ROOT/bgp.dict" -c "$ROOT/reset-bird.sh" \
  -N tcp://127.0.0.1/179 -P BGP -E -q 3 -s 3 -R -K -D 100000 -W 250 \
  -w 250000 -m none -t 1000 -- /usr/bin/python3 -c pass \
  2>&1 | tee "$RUN/formal.log"
status=${PIPESTATUS[0]}
set -e
echo "$status" > "$RUN/exit-status.txt"
[[ "$status" -eq 124 || "$status" -eq 130 ]]
[[ ! -f "$RUN/fuzz/fuzzer_stats" ]] || cp "$RUN/fuzz/fuzzer_stats" "$RUN/fuzzer_stats"

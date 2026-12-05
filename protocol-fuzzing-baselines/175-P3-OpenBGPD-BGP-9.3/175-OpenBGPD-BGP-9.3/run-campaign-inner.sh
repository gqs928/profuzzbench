#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
DURATION=${1:-1800}
[[ -x "$ROOT/tools/afl-fuzz" ]] || { echo "missing AFLNet binary" >&2; exit 2; }
trap 'bash "$ROOT/stop-bgpd.sh"' EXIT
SEEDS="$OPENBGPD_OUT/seeds"
mkdir -p "$SEEDS"
cp "$ROOT"/seeds/*.bin "$SEEDS/"
bash "$ROOT/start-bgpd.sh"
python3 "$ROOT/protocol-smoke.py" 1 | tee "$OPENBGPD_OUT/preflight-smoke.tsv"
command=(
  "$ROOT/tools/afl-fuzz" -n -d -i "$SEEDS" -o "$OPENBGPD_OUT/fuzz"
  -c "$ROOT/reset-bgpd.sh" -N tcp://127.0.0.1/1179 -P BGP -E -q 3 -s "${AFLNET_SEED:-3}" -R -K
  -D 100000 -W 250 -w 250000 -m none -t 10000 -- /usr/bin/python3 -c pass
)
python3 "$ROOT/campaign-wrapper.py" "$DURATION" "$OPENBGPD_OUT/fuzzer.log" "${command[@]}"
cp "$OPENBGPD_OUT/fuzz/plot_data" "$OPENBGPD_OUT/fuzz-stats.csv" 2>/dev/null || true
grep -E '^(execs_done|paths_total|variable_paths|stability|bitmap_cvg|unique_crashes|unique_hangs)[[:space:]]*:' \
  "$OPENBGPD_OUT/fuzz/fuzzer_stats" > "$OPENBGPD_OUT/fuzzer-summary.txt"

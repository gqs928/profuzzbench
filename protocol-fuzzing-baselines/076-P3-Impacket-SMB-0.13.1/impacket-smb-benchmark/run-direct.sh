#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
if [[ $# -ne 3 ]]; then
  echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2
  exit 2
fi
OUTDIR=$1 DURATION=$2 SEED=$3
[[ $DURATION =~ ^[1-9][0-9]*$ ]] || { echo 'duration must be a positive integer' >&2; exit 2; }
[[ $SEED =~ ^[0-9]+$ ]] || { echo 'seed must be a non-negative integer' >&2; exit 2; }
BUILD_ROOT=${IMPACKET_SMB_BUILD_ROOT:-$ROOT/build-direct-smb}
VENV=$BUILD_ROOT/venv
SRC=$BUILD_ROOT/source/impacket-0.13.1
[[ -x "$VENV/bin/python" && -d "$SRC" ]] || "$ROOT/build-direct-smb.sh"
mkdir -p "$OUTDIR/corpus" "$OUTDIR/artifacts" "$OUTDIR/findings"
cp -n "$ROOT"/seeds/* "$OUTDIR/corpus/" 2>/dev/null || true
cp -f "$ROOT/direct-driver-smoke.smb" "$OUTDIR/corpus/direct-driver-smoke.smb"
METRICS=$OUTDIR/target-metrics.json
printf '{"tcp_pdus_sent":0,"processed_pdus":0,"response_bytes_generated":0,"response_bytes_received":0}\n' > "$METRICS"
printf 'implementation=Impacket 0.13.1\ntarget=upstream SMB2 TCP server and SMB2/3 production request parser\nengine=Atheris 3.1.0 / LLVM libFuzzer\nduration_seconds=%s\nseed=%s\ntransport=loopback TCP, RFC 1002 session framing\n' "$DURATION" "$SEED" > "$OUTDIR/run-parameters.txt"
printf 'start_utc=%s\n' "$(date -u +%Y-%m-%dT%H:%M:%SZ)" > "$OUTDIR/run-times.txt"
set +e
PYTHONPATH="$ROOT/vendor:$SRC" DIRECT_SMB_METRICS_PATH="$METRICS" \
  DIRECT_SMB_FINDINGS_DIR="$OUTDIR/findings" \
  "$VENV/bin/python" "$ROOT/fuzz_smb_network.py" -seed="$SEED" \
  -max_total_time="$DURATION" -timeout=2 -rss_limit_mb=3072 -max_len=8192 \
  -print_final_stats=1 -artifact_prefix="$OUTDIR/artifacts/" "$OUTDIR/corpus" \
  2>&1 | tee "$OUTDIR/run.log"
code=${PIPESTATUS[0]}
set -e
printf 'end_utc=%s\nexit_code=%s\n' "$(date -u +%Y-%m-%dT%H:%M:%SZ)" "$code" >> "$OUTDIR/run-times.txt"
python3 "$ROOT/summarize_direct.py" "$OUTDIR/run.log" "$OUTDIR/target-metrics.json" "$OUTDIR/findings/index.json" "$DURATION" "$code" "$OUTDIR/metrics.json"
if [[ $code -eq 0 ]]; then
  python3 - "$OUTDIR/target-metrics.json" <<'PY'
import json, sys
metrics = json.load(open(sys.argv[1], encoding="utf-8"))
if not metrics["processed_pdus"] or not metrics["response_bytes_generated"] or not metrics["response_bytes_received"]:
    raise SystemExit("SMB fuzz inputs did not reach Impacket request processing and return responses")
PY
fi
exit "$code"

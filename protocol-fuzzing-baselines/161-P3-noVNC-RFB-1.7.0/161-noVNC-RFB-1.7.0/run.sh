#!/usr/bin/env bash
set -uo pipefail
if [[ $# -ne 3 ]]; then echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 64; fi
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
OUTDIR="$(realpath -m -- "$1")"; DURATION="$2"; SEED="$3"
if [[ ! "$DURATION" =~ ^[1-9][0-9]*$ || ! "$SEED" =~ ^[0-9]+$ ]]; then echo "duration must be a positive integer and seed a non-negative integer" >&2; exit 64; fi
NODE_BIN="${NODE_BIN:-$(command -v node || true)}"
if [[ -z "$NODE_BIN" || ! -x "$NODE_BIN" ]]; then echo "Node.js is missing; put the pinned Node.js binary on PATH or set NODE_BIN=/path/to/node" >&2; exit 69; fi
NODE_BIN="$(realpath -- "$NODE_BIN")"
export PATH="$(dirname -- "$NODE_BIN"):$PATH"
if [[ ! -x "$ROOT/fuzz/node_modules/.bin/jazzer" ]]; then echo "fuzzer is missing; build this package first" >&2; exit 66; fi
mkdir -p "$OUTDIR/corpus" "$OUTDIR/artifacts" "$OUTDIR/findings" "$OUTDIR/stats" || exit 73
shopt -s nullglob
seed_files=("$ROOT"/seeds/*.bin)
if (( ${#seed_files[@]} == 0 )); then echo "no seed files found in $ROOT/seeds" >&2; exit 66; fi
cp -- "${seed_files[@]}" "$OUTDIR/corpus/" || exit 73
printf 'target=161
mode=noVNC RFB 3.8 client against loopback WebSocket RFB peer; Jazzer inputs are delivered as server messages over the established session
duration_seconds=%s
seed=%s
started_utc=%s
seed_count=%s
finding_policy=fork-isolated; save and continue after target timeouts/crashes; async RFB handler exceptions are saved as unique input+stack findings
' \
  "$DURATION" "$SEED" "$(date -u +%FT%TZ)" "${#seed_files[@]}" > "$OUTDIR/run-parameters.txt"
cd "$ROOT" || exit 72
set +e
FUZZER="$ROOT/fuzz/node_modules/.bin/jazzer"
if [[ ! -x "$FUZZER" ]]; then
  pnpm install --frozen-lockfile --dir "$ROOT/fuzz" || exit 69
fi
FUZZER="$ROOT/fuzz/node_modules/.bin/jazzer"
DIRECT_FINDINGS_DIR="$OUTDIR/findings" DIRECT_STATS_DIR="$OUTDIR/stats" \
  "$FUZZER" "$ROOT/fuzz/fuzz-target.mjs" "$OUTDIR/corpus" --disable_bug_detectors='ssrf' -- \
  -max_total_time="$DURATION" -seed="$SEED" -max_len=65536 -timeout=5 \
  -rss_limit_mb=4096 -fork=1 -ignore_timeouts=1 -ignore_crashes=1 \
  -artifact_prefix="$OUTDIR/artifacts/" -print_final_stats=1 2>&1 | tee "$OUTDIR/run.log"
status=${PIPESTATUS[0]}
stats_files=("$OUTDIR"/stats/stats-*.tsv)
if (( ${#stats_files[@]} == 0 )); then
  echo "direct-driver evidence missing: no fork-worker protocol counters" | tee -a "$OUTDIR/run.log" >&2
  status=1
else
  awk -F '\t' '{c+=$1;i+=$2;m+=$3;h+=$4;e+=$5;u+=$6} END {printf "direct_rfb_stats connections=%d inputs=%d server_messages=%d handler_calls=%d target_exceptions=%d unique_exception_inputs=%d\n",c,i,m,h,e,u}' \
    "${stats_files[@]}" | tee -a "$OUTDIR/run.log"
  if grep -Eq '^direct_rfb_stats connections=[1-9][0-9]* inputs=[1-9][0-9]* server_messages=[1-9][0-9]* handler_calls=[1-9][0-9]* target_exceptions=[0-9]+ unique_exception_inputs=[0-9]+$' "$OUTDIR/run.log"; then
    if grep -Eq '^direct_rfb_stats .* target_exceptions=[1-9][0-9]* ' "$OUTDIR/run.log"; then status=2; fi
  else
    echo "direct-driver evidence invalid: loopback connection or target handler counters are zero" | tee -a "$OUTDIR/run.log" >&2
    status=1
  fi
fi
if compgen -G "$OUTDIR/artifacts/timeout-*" >/dev/null || compgen -G "$OUTDIR/artifacts/crash-*" >/dev/null || compgen -G "$OUTDIR/artifacts/oom-*" >/dev/null; then status=2; fi
printf '%s\n' "$status" > "$OUTDIR/exit-code"
exit "$status"

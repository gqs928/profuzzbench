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
BUILD_ROOT=${PJSIP_BUILD_ROOT:-$ROOT/build-direct-sip}
FUZZER=${PJSIP_NETWORK_FUZZER:-$BUILD_ROOT/pjproject-2.17/tests/fuzz/fuzz-sip-network}
[[ -x $FUZZER ]] || { echo "missing network fuzzer: $FUZZER (run ./build-direct-sip.sh first)" >&2; exit 2; }
[[ -d $BUILD_ROOT/seeds ]] || { echo "missing seed corpus: $BUILD_ROOT/seeds" >&2; exit 2; }
mkdir -p "$OUTDIR/corpus" "$OUTDIR/artifacts"
cp -n "$BUILD_ROOT"/seeds/* "$OUTDIR/corpus/" 2>/dev/null || true
printf 'target=PJSIP 2.17 SIP UDP receive transport and production parser\nengine=LLVM libFuzzer + ASan\nduration_seconds=%s\nseed=%s\nserver=loopback UDP, ephemeral port\n' "$DURATION" "$SEED" > "$OUTDIR/run-parameters.txt"
printf 'start_utc=%s\n' "$(date -u +%Y-%m-%dT%H:%M:%SZ)" > "$OUTDIR/run-times.txt"
set +e
ASAN_OPTIONS=${ASAN_OPTIONS:-abort_on_error=1:symbolize=0:detect_leaks=0} \
  "$FUZZER" -seed="$SEED" -max_total_time="$DURATION" -timeout=2 \
  -rss_limit_mb=2048 -max_len=5120 -print_final_stats=1 \
  -artifact_prefix="$OUTDIR/artifacts/" "$OUTDIR/corpus" 2>&1 | tee "$OUTDIR/run.log"
code=${PIPESTATUS[0]}
set -e
printf 'end_utc=%s\nexit_code=%s\n' "$(date -u +%Y-%m-%dT%H:%M:%SZ)" "$code" >> "$OUTDIR/run-times.txt"
python3 "$ROOT/summarize_direct.py" "$OUTDIR/run.log" "$DURATION" "$code" "$OUTDIR/metrics.json"
if [[ $code -eq 0 ]]; then
  python3 - "$OUTDIR/run.log" <<'PY'
import re, sys
log = open(sys.argv[1], encoding='utf-8', errors='replace').read()
matches = re.findall(r'DIRECT_SIP_METRICS packets_sent=(\d+) parsed_requests=(\d+) responses_sent=(\d+) replies_received=(\d+)', log)
if not matches:
    raise SystemExit('missing direct SIP metrics')
sent, parsed, responded, replies = map(int, matches[-1])
print(f'DIRECT_SIP_ACCEPTANCE packets_sent={sent} parsed_requests={parsed} responses_sent={responded} replies_received={replies}')
if not sent or not parsed or not responded or not replies:
    raise SystemExit('direct SIP request/response path did not complete')
PY
  code=$?
fi
exit "$code"

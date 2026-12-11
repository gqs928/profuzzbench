#!/usr/bin/env bash
set -Eeuo pipefail
ROOT="$(cd -- "$(dirname -- "$0")/.." && pwd)"
SRC="$ROOT/source/complete/bacnet-stack-bacnet-stack-1.7.0"
if [[ $# -ne 3 ]]; then echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 2; fi
OUTDIR="$(realpath -m -- "$1")"; DURATION="$2"; SEED="$3"
[[ "$DURATION" =~ ^[1-9][0-9]*$ && "$SEED" =~ ^[0-9]+$ ]] || { echo "duration/seed invalid" >&2; exit 2; }
[[ ! -e "$OUTDIR" || -z "$(find "$OUTDIR" -mindepth 1 -maxdepth 1 -print -quit)" ]] || { echo "OUTDIR must be empty" >&2; exit 2; }
mkdir -p "$OUTDIR/corpus" "$OUTDIR/artifacts"
cp "$ROOT"/seeds/*.bin "$OUTDIR/corpus/"
"$ROOT/direct-udp/build.sh" > "$OUTDIR/build.log" 2>&1
printf 'duration=%s\nseed=%s\n' "$DURATION" "$SEED" > "$OUTDIR/parameters.txt"
date -u '+%FT%TZ' > "$OUTDIR/start-time-utc.txt"
set +e
ASAN_OPTIONS=detect_leaks=0 timeout --signal=INT --kill-after=10s 4h "$SRC/bin/fuzz-libfuzzer" "$OUTDIR/corpus" \
  -max_total_time="${DURATION}s" -timeout=5 -rss_limit_mb=2048 -max_len=1493 -seed="$SEED" \
  -artifact_prefix="$OUTDIR/artifacts/" > "$OUTDIR/fuzz.log" 2>&1
rc=$?
set -e
echo "$rc" > "$OUTDIR/exit-code.txt"
date -u '+%FT%TZ' > "$OUTDIR/end-time-utc.txt"
[[ $rc -eq 0 ]] || exit "$rc"
python3 - "$OUTDIR/fuzz.log" <<'PYCOUNTERS'
import re,sys
s=open(sys.argv[1],errors='replace').read()
m=re.findall(r'BACNETIP_DIRECT_FINAL inputs=(\d+) udp_sent=(\d+) udp_received=(\d+) bvlc_decoded=(\d+) target_handler_calls=(\d+) responses=(\d+) socket_errors=(\d+)',s)
if not m: raise SystemExit('missing final direct UDP counters')
a=list(map(int,m[-1]))
if not (a[0]==a[1]==a[2]==a[3]==a[4] and a[5]>=0 and a[6]==0 and a[0]>0): raise SystemExit(f'direct UDP counters mismatch: {a}')
PYCOUNTERS
python3 - "$DURATION" "$OUTDIR/fuzz.log" "$OUTDIR/completion-status.txt" <<'PYRUN'
from pathlib import Path
import re,sys
s=Path(sys.argv[2]).read_text(errors='replace')
m=re.findall(r'Done [0-9]+ runs in ([0-9]+(?:\.[0-9]+)?) second',s)
observed=float(m[-1]) if m else 0
requested=int(sys.argv[1])
if observed+2<requested:
 Path(sys.argv[3]).write_text(f'acceptance=INCOMPLETE\nrequested_seconds={requested}\nobserved_seconds={observed}\n'); raise SystemExit(74)
Path(sys.argv[3]).write_text(f'acceptance=COMPLETE\nrequested_seconds={requested}\nobserved_seconds={observed}\n')
PYRUN

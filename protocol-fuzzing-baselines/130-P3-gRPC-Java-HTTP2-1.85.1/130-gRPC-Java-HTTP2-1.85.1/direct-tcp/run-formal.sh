#!/usr/bin/env bash
set -Eeuo pipefail
ROOT="$(cd -- "$(dirname -- "$0")" && pwd)"
BENCH="$(cd -- "$ROOT/.." && pwd)"
JAVA_HOME="${JAVA_HOME:-}"
JAVA="${JAVA_HOME:+$JAVA_HOME/bin/java}"
JAVA="${JAVA:-$(command -v java || true)}"
if [[ $# -ne 3 ]]; then echo 'usage: run-formal.sh OUTDIR DURATION_SECONDS SEED' >&2; exit 2; fi
OUTDIR="$1"; DURATION="$2"; SEED="$3"
[[ $DURATION =~ ^[1-9][0-9]*$ && $SEED =~ ^[0-9]+$ ]] || { echo 'duration and seed must be non-negative integers; duration must be positive' >&2; exit 2; }
[[ -x "$JAVA" ]] || { echo 'java runtime not found; set JAVA_HOME to a JDK' >&2; exit 2; }
OUTDIR="$(realpath -m -- "$OUTDIR")"
if [[ -e "$OUTDIR" && -n "$(find "$OUTDIR" -mindepth 1 -maxdepth 1 -print -quit)" ]]; then
  echo "Refusing to overwrite non-empty run directory: $OUTDIR" >&2; exit 2
fi
mkdir -p "$OUTDIR/corpus" "$OUTDIR/artifacts"
cp -a "$BENCH/seeds/corpus/." "$OUTDIR/corpus/"
"$ROOT/build.sh" > "$OUTDIR/direct-tcp-preflight.log" 2>&1
CP="$(cat "$ROOT/classpath.txt")"
printf 'requested_seconds=%s\nrequested_seed=%s\nseed_effect=Jazzer -seed=%s\n' "$DURATION" "$SEED" "$SEED" > "$OUTDIR/run-parameters.txt"
date -u '+%FT%TZ' > "$OUTDIR/start-time-utc.txt"
set +e
"$JAVA" -Dgrpc.java.jazzer.runtime=true -cp "$CP" com.code_intelligence.jazzer.Jazzer \
  --target_class=io.grpc.GrpcJavaHttp2DirectFuzzer \
  --instrumentation_includes='io.grpc.**' --coverage_report="$OUTDIR/coverage-report.txt" \
  --coverage_dump="$OUTDIR/coverage.exec" -seed="$SEED" -max_total_time="${DURATION}s" \
  -timeout=5 -rss_limit_mb=2048 -artifact_prefix="$OUTDIR/artifacts/" "$OUTDIR/corpus" \
  > "$OUTDIR/fuzz.log" 2>&1
rc=$?
set -e
printf '%s\n' "$rc" > "$OUTDIR/exit-code.txt"
date -u '+%FT%TZ' > "$OUTDIR/end-time-utc.txt"
if [[ $rc -ne 0 ]]; then
  printf 'acceptance=FAIL\nexit_code=%s\n' "$rc" > "$OUTDIR/completion-status.txt"
  exit "$rc"
fi
if ! grep -q '^DIRECT_TCP_HTTP2_FINAL connections=[1-9][0-9]* .*target_parser_calls=[1-9][0-9]* socket_errors=0$' "$OUTDIR/fuzz.log"; then
  printf 'acceptance=FAIL\nreason=missing direct TCP counters or socket errors\n' > "$OUTDIR/completion-status.txt"
  exit 74
fi
elapsed=$(python3 - "$OUTDIR/fuzz.log" <<'PY'
from pathlib import Path
import re, sys
matches = re.findall(r"Done [0-9]+ runs in ([0-9]+(?:\.[0-9]+)?) second", Path(sys.argv[1]).read_text(errors="replace"))
print(matches[-1] if matches else 0)
PY
)
python3 - "$DURATION" "$elapsed" "$OUTDIR/completion-status.txt" <<'PY'
from pathlib import Path
import sys
requested, observed = int(sys.argv[1]), float(sys.argv[2])
if observed + 2 < requested:
    Path(sys.argv[3]).write_text(f"acceptance=INCOMPLETE\nrequested_seconds={requested}\nobserved_seconds={observed}\n")
    raise SystemExit(74)
Path(sys.argv[3]).write_text(f"acceptance=COMPLETE\nrequested_seconds={requested}\nobserved_seconds={observed}\n")
PY
"$JAVA" -cp "$CP" io.grpc.GrpcJavaHttp2DirectFuzzer "$OUTDIR/corpus" > "$OUTDIR/corpus-replay.log" 2>&1
replay_files=$(find "$OUTDIR/corpus" -maxdepth 1 -type f | wc -l)
grep -q "DIRECT_TCP_HTTP2_CORPUS connections=$replay_files .*service_calls=$replay_files target_parser_calls=$replay_files socket_errors=0" "$OUTDIR/corpus-replay.log"

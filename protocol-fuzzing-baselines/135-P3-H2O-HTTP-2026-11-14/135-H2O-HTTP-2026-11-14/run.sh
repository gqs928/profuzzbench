#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd -- "$(dirname -- "$0")" && pwd)
if [[ $# -ne 3 ]]; then echo "usage: ./run.sh OUTDIR DURATION_SECONDS SEED" >&2; exit 2; fi
OUT=$1; DURATION=$2; SEED=$3
[[ $DURATION =~ ^[1-9][0-9]*$ && $SEED =~ ^[0-9]+$ ]] || { echo 'duration and seed must be nonnegative integers (duration positive)' >&2; exit 2; }
[[ $OUT = /* ]] || OUT="$ROOT/$OUT"
OUT=$(realpath -m -- "$OUT")
[[ ! -e $OUT ]] || { echo "refusing to overwrite: $OUT" >&2; exit 2; }
mkdir -p "$OUT"
if [[ ! -x "$ROOT/results/build/bin/h2o-fuzzer-http1" || ! -x "$ROOT/results/build/bin/h2o-fuzzer-http2" || ! -x "$ROOT/results/build/bin/h2o-fuzzer-url" ]]; then sh "$ROOT/build.sh"; fi
printf 'target=H2O HTTP/1 + HTTP/2 accepted-connection harnesses and URL parser
seconds_per_target=%s
requested_seed=%s
' "$DURATION" "$SEED" > "$OUT/run-parameters.txt"
cd "$ROOT/source"
for target in http1 http2 url; do
  case $target in
    http1) bin="$ROOT/results/build/bin/h2o-fuzzer-http1"; seed_dir="$ROOT/seeds/http1-corpus" ;;
    http2) bin="$ROOT/results/build/bin/h2o-fuzzer-http2"; seed_dir="$ROOT/seeds/http2-corpus" ;;
    url) bin="$ROOT/results/build/bin/h2o-fuzzer-url"; seed_dir="$ROOT/seeds/url-corpus" ;;
  esac
  mkdir -p "$OUT/$target/corpus" "$OUT/$target/artifacts"
  cp -a "$seed_dir/." "$OUT/$target/corpus/"
  ASAN_OPTIONS=detect_leaks=0 "$bin" -seed="$SEED" -max_total_time="$DURATION" -max_len=1048576 \
    -artifact_prefix="$OUT/$target/artifacts/" "$OUT/$target/corpus" > "$OUT/$target/fuzz.log" 2>&1
done

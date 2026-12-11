#!/bin/sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
if [ "$#" -ne 3 ]; then echo 'usage: ./run.sh OUTDIR DURATION_SECONDS SEED' >&2; exit 2; fi
OUT=$1; DURATION=$2; SEED=$3
case "$DURATION:$SEED" in *[!0-9:]*|:*) echo 'duration and seed must be integers' >&2; exit 2;; esac
[ "$DURATION" -gt 0 ] || { echo 'duration must be positive' >&2; exit 2; }
case "$OUT" in /*) ;; *) OUT="$ROOT/$OUT";; esac
[ ! -e "$OUT" ] || { echo "refusing to overwrite: $OUT" >&2; exit 2; }
mkdir -p "$OUT/corpus" "$OUT/artifacts"
PY_DEPS=${BACPYPES_PYTHON_DEPS:-${TMPDIR:-/tmp}/bacpypes-atheris-0186}
mkdir -p "$PY_DEPS"
WHEEL=$(find "$ROOT/deps" -maxdepth 1 -type f -name 'atheris-3.1.0-*.whl' -print -quit)
[ -n "$WHEEL" ] || { echo 'packaged Atheris wheel is missing' >&2; exit 2; }
if ! PYTHONPATH="$PY_DEPS" python3.13 -c 'import atheris' >/dev/null 2>&1; then
  python3.13 -m pip install --no-index --no-deps --target "$PY_DEPS" "$WHEEL"
fi
export PYTHONPATH="$PY_DEPS${PYTHONPATH:+:$PYTHONPATH}"
find "$ROOT/seeds" -maxdepth 1 -type f -name '*.bin' -exec cp -n {} "$OUT/corpus/" \;
printf 'target=BACpypes BACnet/IP loopback UDP service
requested_seconds=%s
seed=%s
' "$DURATION" "$SEED" > "$OUT/run-parameters.txt"
set +e
"$ROOT/run_fuzz.sh" -seed="$SEED" -max_total_time="$DURATION" -max_len=1476 -artifact_prefix="$OUT/artifacts/" "$OUT/corpus" > "$OUT/fuzz.log" 2>&1
status=$?
set -e
tail -n 1 "$OUT/fuzz.log"
gzip -f "$OUT/fuzz.log"
exit "$status"

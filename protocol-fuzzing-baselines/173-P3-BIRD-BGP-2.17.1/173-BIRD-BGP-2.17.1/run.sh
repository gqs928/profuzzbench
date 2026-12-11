#!/usr/bin/env bash
set -uo pipefail
if [[ $# -ne 3 ]]; then echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 64; fi
HERE="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"; ROOT="${RUN_ENTRY_TARGET_ROOT:-$HERE}"
OUTDIR="$(realpath -m -- "$1")"; DURATION="$2"; SEED="$3"
if [[ ! "$DURATION" =~ ^[1-9][0-9]*$ || ! "$SEED" =~ ^[0-9]+$ ]]; then echo "duration must be a positive integer and seed a non-negative integer" >&2; exit 64; fi
STATE_ALGO="${AFLNET_STATE_ALGO:-3}"; SEED_ALGO="${AFLNET_SEED_ALGO:-2}"
[[ "$STATE_ALGO" =~ ^[123]$ ]] || { echo 'AFLNET_STATE_ALGO must be 1, 2, or 3' >&2; exit 64; }
[[ "$SEED_ALGO" =~ ^[123]$ ]] || { echo 'AFLNET_SEED_ALGO must be 1, 2, or 3' >&2; exit 64; }
[[ -x "$ROOT/tools/aflnet/afl-fuzz" && -x "$ROOT/build/bird" && -f "$ROOT/bird-bgp.conf" ]] || { echo "run ./build.sh and set RUN_ENTRY_TARGET_ROOT to the extracted 173 package root" >&2; exit 66; }
command -v timeout >/dev/null || { echo "GNU timeout is required" >&2; exit 69; }
if [[ -e "$OUTDIR" ]]; then echo "output path must not already exist: $OUTDIR" >&2; exit 73; fi
mkdir -p "$OUTDIR/seeds" || exit 73; cp "$ROOT"/seeds/*.bin "$OUTDIR/seeds/" || exit 66
printf 'target=173\nmode=BIRD 2.17.1 BGP peer; AFLNet response-state feedback; no source coverage\nduration_seconds=%s\nseed=%s\nseed_forwarding=metadata only; AFLNet -s selects a seed algorithm, not an RNG seed\nstate_selection_algorithm=%s\nseed_selection_algorithm=%s\nstarted_utc=%s\n' "$DURATION" "$SEED" "$STATE_ALGO" "$SEED_ALGO" "$(date -u +%FT%TZ)" > "$OUTDIR/run-parameters.txt"
export RUN_DIR="$OUTDIR"
bash "$ROOT/start-bird.sh" || { status=$?; printf '%s\n' "$status" > "$OUTDIR/exit-code"; exit "$status"; }
cleanup() { bash "$ROOT/stop-bird.sh" >/dev/null 2>&1 || true; }
trap cleanup EXIT INT TERM HUP
set +e
timeout --signal=INT --kill-after=10s "${DURATION}s" "$ROOT/tools/aflnet/afl-fuzz" -n -d -i "$OUTDIR/seeds" -o "$OUTDIR/fuzz" \
  -x "$ROOT/bgp.dict" -c "$ROOT/reset-bird.sh" -N tcp://127.0.0.1/179 -P BGP -E -q "$STATE_ALGO" -s "$SEED_ALGO" -R -K -D 100000 -W 250 -w 250000 -m none -t 1000 \
  -- /usr/bin/python3 -c pass 2>&1 | tee "$OUTDIR/run.log"
status=${PIPESTATUS[0]}
printf '%s\n' "$status" > "$OUTDIR/engine-exit-code"
printf 'ended_utc=%s\n' "$(date -u +%FT%TZ)" > "$OUTDIR/run-end-utc.txt"
if [[ "$status" -eq 124 || "$status" -eq 130 || "$status" -eq 0 ]]; then status=0; else echo "AFLNet did not stop cleanly or ended early (engine exit $status)" >&2; fi
[[ ! -f "$OUTDIR/fuzz/fuzzer_stats" ]] || cp "$OUTDIR/fuzz/fuzzer_stats" "$OUTDIR/fuzzer_stats"
printf '%s\n' "$status" > "$OUTDIR/exit-code"
exit "$status"

#!/usr/bin/env bash
set -uo pipefail
if [[ $# -ne 3 ]]; then echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 64; fi
HERE="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"; OUTDIR="$(realpath -m -- "$1")"; DURATION="$2"; SEED="$3"
[[ "$DURATION" =~ ^[1-9][0-9]*$ && "$SEED" =~ ^[0-9]+$ ]] || { echo 'duration must be positive seconds and seed non-negative integer' >&2; exit 64; }
STATE_AWARE="${AFLNET_STATE_AWARE:-1}"; STATE_ALGO="${AFLNET_STATE_ALGO:-2}"; SEED_ALGO="${AFLNET_SEED_ALGO:-2}"
[[ "$STATE_AWARE" == 0 || "$STATE_AWARE" == 1 ]] || { echo 'AFLNET_STATE_AWARE must be 0 or 1' >&2; exit 64; }
[[ -x "$HERE/build/gobgpd" && -x "$HERE/tools/afl-fuzz" ]] || { echo 'run ./build.sh and ./prepare-aflnet.sh first' >&2; exit 66; }
[[ ! -e "$OUTDIR" ]] || { echo "output path already exists: $OUTDIR" >&2; exit 73; }
mkdir -p "$OUTDIR/seeds" || exit 73; cp "$HERE"/seeds/*.bin "$OUTDIR/seeds/" || exit 66
printf 'target=174\nmode=GoBGP v4.11.0 BGP peer state over TCP/179\nduration_seconds=%s\nseed=%s\nseed_forwarding=metadata only; AFLNet 2.56b does not expose an RNG seed option\nstate_aware=%s\nstate_selection_algorithm=%s\nseed_selection_algorithm=%s\nstarted_utc=%s\n' "$DURATION" "$SEED" "$STATE_AWARE" "$STATE_ALGO" "$SEED_ALGO" "$(date -u +%FT%TZ)" > "$OUTDIR/run-parameters.txt"
export RUN_DIR="$OUTDIR"
bash "$HERE/start-gobgpd.sh" || { rc=$?; printf '%s\n' "$rc" > "$OUTDIR/exit-code"; exit "$rc"; }
cleanup(){ bash "$HERE/stop-gobgpd.sh" >/dev/null 2>&1 || true; }; trap cleanup EXIT INT TERM HUP
set +e
aflnet_args=(-R)
if [[ "$STATE_AWARE" == 1 ]]; then aflnet_args+=(-E -q "$STATE_ALGO" -s "$SEED_ALGO"); fi
timeout --signal=INT --kill-after=10s "${DURATION}s" "$HERE/tools/afl-fuzz" -n -d -i "$OUTDIR/seeds" -o "$OUTDIR/fuzz" -x "$HERE/bgp.dict" -c "$HERE/reset-gobgpd.sh" -N tcp://127.0.0.1/179 -P BGP "${aflnet_args[@]}" -K -D 100000 -W 250 -w 10000 -m none -t 1000 -- /usr/bin/python3 -c pass 2>&1 | tee "$OUTDIR/run.log"
rc=${PIPESTATUS[0]}; printf '%s\n' "$rc" > "$OUTDIR/engine-exit-code"; set -e
if [[ "$rc" -eq 124 || "$rc" -eq 130 || "$rc" -eq 0 ]]; then rc=0; else echo 'AFLNet did not stop cleanly or ended early' >&2; [[ "$rc" -ne 0 ]] || rc=1; fi
[[ ! -f "$OUTDIR/fuzz/fuzzer_stats" ]] || cp "$OUTDIR/fuzz/fuzzer_stats" "$OUTDIR/fuzzer_stats"
printf '%s\n' "$rc" > "$OUTDIR/exit-code"; exit "$rc"

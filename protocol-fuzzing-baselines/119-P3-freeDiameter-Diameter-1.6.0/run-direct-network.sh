#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
if [[ $# -ne 3 ]]; then echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 2; fi
OUTDIR=$(realpath -m -- "$1"); DURATION=$2; SEED=$3
[[ $DURATION =~ ^[1-9][0-9]*$ && $SEED =~ ^[0-9]+$ ]] || { echo "duration must be positive and seed non-negative" >&2; exit 2; }
[[ ! -e $OUTDIR || -d $OUTDIR ]] || { echo "output path must be a directory" >&2; exit 2; }
mkdir -p "$OUTDIR"
[[ -z "$(find "$OUTDIR" -mindepth 1 -maxdepth 1 -print -quit)" ]] || { echo "output directory must be empty" >&2; exit 2; }
BUILD=${FREEDIAMETER_BUILD:-/tmp/fd119-build}
DEPS=${FREEDIAMETER_DEPS:-/tmp/fd119-deps}
PORT=${DIAMETER_PORT:-$((30000 + SEED % 20000))}
WORK=$(mktemp -d "${TMPDIR:-/tmp}/freediameter-direct.XXXXXX")
PID=
cleanup() {
  if [[ -n ${PID:-} ]]; then kill -INT "$PID" 2>/dev/null || true; wait "$PID" 2>/dev/null || true; fi
  rm -rf "$WORK"
}
trap cleanup EXIT INT TERM
echo 'Identity = "server.example.net";' > "$WORK/server.conf"
cat >> "$WORK/server.conf" <<EOF
Realm = "example.net";
Port = $PORT;
SecPort = 0;
ListenOn = "127.0.0.1";
No_SCTP;
LoadExtension = "$BUILD/extensions/acl_wl.fdx" : "$WORK/peers";
EOF
echo 'ALLOW_IPSEC client.example.net' > "$WORK/peers"
LD_LIBRARY_PATH="$DEPS/usr/lib/x86_64-linux-gnu:$BUILD/libfdproto:$BUILD/libfdcore${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}" "$BUILD/freeDiameterd/freeDiameterd" --version > "$OUTDIR/target-version.txt" 2>&1
printf 'target_version=1.6.0\nport=%s\nrequested_seconds=%s\nseed=%s\nbuild_dir=%s\n' "$PORT" "$DURATION" "$SEED" "$BUILD" > "$OUTDIR/run-metadata.txt"
LD_LIBRARY_PATH="$DEPS/usr/lib/x86_64-linux-gnu:$BUILD/libfdproto:$BUILD/libfdcore${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}" "$BUILD/freeDiameterd/freeDiameterd" -c "$WORK/server.conf" > "$OUTDIR/target.log" 2>&1 & PID=$!
ready=0
for _ in $(seq 1 50); do
  if kill -0 "$PID" 2>/dev/null && grep -q 'Local port' "$OUTDIR/target.log"; then ready=1; break; fi
  sleep 0.1
done
[[ $ready -eq 1 ]] || { cat "$OUTDIR/target.log" >&2; exit 1; }
python3 "$ROOT/fuzzer/diameter_tcp_mutator.py" "$ROOT/seeds/corpus" --duration "$DURATION" --seed "$SEED" --port "$PORT" | tee "$OUTDIR/fuzzer.log"
if kill -0 "$PID" 2>/dev/null; then echo alive > "$OUTDIR/target-final-state.txt"; else echo exited > "$OUTDIR/target-final-state.txt"; fi
kill -INT "$PID" 2>/dev/null || true
set +e
wait "$PID"
rc=$?
set -e
PID=
printf '%s\n' "$rc" > "$OUTDIR/target-exit-code.txt"
exit 0

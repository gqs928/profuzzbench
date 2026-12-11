#!/usr/bin/env bash
set -uo pipefail
if [[ $# -ne 3 ]]; then echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 64; fi
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
OUTDIR="$(realpath -m -- "$1")"; DURATION="$2"; SEED="$3"
if [[ ! "$DURATION" =~ ^[1-9][0-9]*$ || ! "$SEED" =~ ^[0-9]+$ || "$SEED" -gt 4294967295 ]]; then echo "duration must be positive and seed must be 0..4294967295" >&2; exit 64; fi
QEMU_BIN="${QEMU_BIN:-/usr/bin/qemu-system-x86_64}"
for f in "$ROOT/work/kernel-build-lio/arch/x86/boot/bzImage" "$ROOT/work/lio-initramfs.cpio.gz" "$ROOT/work/kcov_iscsi_fuzzer"; do
  [[ -e "$f" ]] || { echo "required packaged VM asset is missing: $f" >&2; exit 66; }
done
command -v "$QEMU_BIN" >/dev/null 2>&1 || { echo "QEMU executable not found: $QEMU_BIN" >&2; exit 127; }
mkdir -p "$OUTDIR" || exit 73
printf 'target=166\nmode=Linux LIO iSCSI initial Login parser with KCOV/KASAN in rootless QEMU TCG\nduration_seconds=%s\nseed=%s\nqemu=%s\nstarted_utc=%s\n' \
  "$DURATION" "$SEED" "$(command -v "$QEMU_BIN")" "$(date -u +%FT%TZ)" > "$OUTDIR/run-parameters.txt"
python3 "$ROOT/fuzz/host-tcp-relay.py" 3261 127.0.0.1 3260 > "$OUTDIR/relay.log" 2>&1 &
RELAY_PID=$!
cleanup() { kill "$RELAY_PID" 2>/dev/null || true; wait "$RELAY_PID" 2>/dev/null || true; }
trap cleanup EXIT INT TERM
sleep 1
set +e
QEMU_BIN="$QEMU_BIN" LIO_DURATION="$DURATION" LIO_SEED="$SEED" LIO_OUTDIR="$OUTDIR" "$ROOT/fuzz/run-qemu-guest.sh" 2>&1 | tee "$OUTDIR/run.log"
status=${PIPESTATUS[0]}
printf '%s\n' "$status" > "$OUTDIR/exit-code"
exit "$status"

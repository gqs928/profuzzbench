#!/usr/bin/env bash
set -uo pipefail
if [[ $# -ne 3 ]]; then echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 64; fi
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
OUTDIR="$(realpath -m -- "$1")"; DURATION="$2"; SEED="$3"
if [[ ! "$DURATION" =~ ^[1-9][0-9]*$ || ! "$SEED" =~ ^[0-9]+$ ]]; then echo "duration must be a positive integer and seed a non-negative integer" >&2; exit 64; fi
STARTUP_TIMEOUT="${STARTUP_TIMEOUT_SECONDS:-300}"
if [[ ! "$STARTUP_TIMEOUT" =~ ^[1-9][0-9]*$ ]]; then echo "STARTUP_TIMEOUT_SECONDS must be a positive integer" >&2; exit 64; fi
SYZ="$ROOT/work/syzkaller"
for f in "$SYZ/bin/syz-manager" "$SYZ/bin/syz-db" "$ROOT/work/kernel-build-defconfig/arch/x86/boot/bzImage" "$ROOT/work/qemu-tcg" "$ROOT/results-corpus.db"; do
  [[ -e "$f" ]] || { echo "required packaged VM asset is missing: $f" >&2; exit 66; }
done
mkdir -p "$OUTDIR/manager" || exit 73
# QEMU uses a Unix-domain QMP socket below workdir. Keep the path passed to
# sockaddr_un short even when the requested OUTDIR is deeply nested. Put this
# real temporary directory under the user's home: the guest overlays /tmp and
# /var, which would hide syzkaller's SSH key while its init script is running.
short_parent="$(getent passwd "$(id -u)" | cut -d: -f6)"
[[ -d "$short_parent" ]] || { echo "cannot find the current user's home directory" >&2; exit 73; }
short_root="$(mktemp -d "$short_parent/.syz158.XXXXXX")" || exit 73
manager_workdir="$short_root"
cp "$ROOT/results-corpus.db" "$manager_workdir/corpus.db" || { rm -rf -- "$short_root"; exit 73; }
python3 - "$ROOT/run-manager.json" "$OUTDIR/manager/config.json" "$ROOT" "$manager_workdir" <<'PY'
import json, sys
source, destination, root, workdir = sys.argv[1:]
with open(source, encoding="utf-8") as handle:
    config = json.load(handle)
config["workdir"] = workdir
config["kernel_obj"] = root + "/work/kernel-build-defconfig"
config["kernel_src"] = root + "/work/kernel-src"
config["syzkaller"] = root + "/work/syzkaller"
config["vm"]["kernel"] = root + "/work/kernel-build-defconfig/arch/x86/boot/bzImage"
config["vm"]["qemu"] = root + "/work/qemu-tcg"
with open(destination, "w", encoding="utf-8") as handle:
    json.dump(config, handle, indent=2)
    handle.write("\n")
PY
cp "$ROOT/results-corpus.db" "$OUTDIR/manager/corpus.db" || exit 73
printf 'target=158\nmode=Linux ksmbd SMB2 NEGOTIATE with KCOV/KASAN in rootless QEMU TCG\nduration_seconds=%s\nseed=%s\nseed_forwarding=recorded only; syzkaller manager does not expose an RNG seed flag\nstarted_utc=%s\n' \
  "$DURATION" "$SEED" "$(date -u +%FT%TZ)" > "$OUTDIR/run-parameters.txt"
printf 'startup_timeout_seconds=%s\n' "$STARTUP_TIMEOUT" >> "$OUTDIR/run-parameters.txt"
"$SYZ/bin/syz-manager" -config "$OUTDIR/manager/config.json" -debug > "$OUTDIR/run.log" 2>&1 &
manager_pid=$!
signal_manager() {
  kill -INT "$manager_pid" 2>/dev/null || true
}
cleanup_short_root() {
  if [[ -d "$manager_workdir" ]]; then
    cp -a "$manager_workdir/." "$OUTDIR/manager/" 2>/dev/null || true
  fi
  rm -rf -- "$short_root"
}
handle_signal() {
  signal_manager
  wait "$manager_pid" 2>/dev/null || true
  cleanup_short_root
  exit 130
}
trap handle_signal INT TERM HUP

# QEMU boot and SSH setup can take close to a minute on this TCG profile. The
# requested fuzz interval starts only once syz-manager launches syz-executor.
startup_deadline=$((SECONDS + STARTUP_TIMEOUT))
while ! grep -qE 'running command:.*syz-executor runner' "$OUTDIR/run.log" 2>/dev/null; do
  if ! kill -0 "$manager_pid" 2>/dev/null; then
    set +e
    wait "$manager_pid"
    manager_status=$?
    cleanup_short_root
    printf '%s\n' "$manager_status" > "$OUTDIR/manager-exit-code"
    printf 'manager_exited_before_executor\n' > "$OUTDIR/completion-reason"
    printf '%s\n' "$manager_status" > "$OUTDIR/exit-code"
    exit "$manager_status"
  fi
  if (( SECONDS >= startup_deadline )); then
    signal_manager
    set +e
    wait "$manager_pid"
    manager_status=$?
    cleanup_short_root
    printf '%s\n' "$manager_status" > "$OUTDIR/manager-exit-code"
    printf 'startup_timeout_before_executor\n' > "$OUTDIR/completion-reason"
    printf '124\n' > "$OUTDIR/exit-code"
    exit 124
  fi
  sleep 1
done

active_started="$(date -u +%FT%TZ)"
printf 'active_started_utc=%s\n' "$active_started" >> "$OUTDIR/run-parameters.txt"
active_start=$SECONDS
while (( SECONDS - active_start < DURATION )); do
  if ! kill -0 "$manager_pid" 2>/dev/null; then
    set +e
    wait "$manager_pid"
    manager_status=$?
    cleanup_short_root
    printf '%s\n' "$manager_status" > "$OUTDIR/manager-exit-code"
    printf 'manager_exited_during_active_interval\n' > "$OUTDIR/completion-reason"
    printf '%s\n' "$manager_status" > "$OUTDIR/exit-code"
    exit "$manager_status"
  fi
  sleep 0.2
done

kill -INT "$manager_pid" 2>/dev/null || true
set +e
wait "$manager_pid"
manager_status=$?
cleanup_short_root
printf '%s\n' "$manager_status" > "$OUTDIR/manager-exit-code"
printf 'active_duration_elapsed\n' > "$OUTDIR/completion-reason"
if [[ "$manager_status" -eq 0 || "$manager_status" -eq 130 ]]; then status=0; else status="$manager_status"; fi
printf '%s\n' "$status" > "$OUTDIR/exit-code"
exit "$status"

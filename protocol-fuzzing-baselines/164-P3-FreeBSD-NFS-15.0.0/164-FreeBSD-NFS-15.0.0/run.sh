#!/usr/bin/env bash
set -uo pipefail
if [[ $# -ne 3 ]]; then echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2; exit 64; fi
HERE="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
if [[ -n "${RUN_ENTRY_TARGET_ROOT:-}" ]]; then
  ROOT="$(realpath -- "$RUN_ENTRY_TARGET_ROOT")"
elif [[ -f "$HERE/ACCEPTANCE.md" && -d "$HERE/fuzz" ]]; then
  ROOT="$HERE"
else
  ROOT="$(cd -- "$HERE/../../../164-FreeBSD-NFS-15.0.0" 2>/dev/null && pwd)"
fi
OUTDIR="$(realpath -m -- "$1")"; DURATION="$2"; SEED="$3"
if [[ ! "$DURATION" =~ ^[1-9][0-9]*$ || ! "$SEED" =~ ^[0-9]+$ ]]; then echo "duration must be a positive integer and seed a non-negative integer" >&2; exit 64; fi
[[ -f "$ROOT/fuzz/nfs_dtrace_fuzzer.py" && -f "$ROOT/fuzz/prepare_guest_seed.py" ]] || { echo "copy this overlay into the extracted 164-FreeBSD-NFS-15.0.0 package or set RUN_ENTRY_TARGET_ROOT" >&2; exit 66; }
for tool in python3 ssh ssh-keygen sha256sum xz; do command -v "$tool" >/dev/null 2>&1 || { echo "required tool is missing: $tool" >&2; exit 69; }; done
QEMU="${QEMU:-qemu-system-x86_64}"; QEMU_IMG="${QEMU_IMG:-qemu-img}"
MKISOFS="${MKISOFS:-$(command -v genisoimage || command -v mkisofs || true)}"
command -v "$QEMU" >/dev/null 2>&1 || { echo "QEMU is required: $QEMU" >&2; exit 69; }
command -v "$QEMU_IMG" >/dev/null 2>&1 || { echo "qemu-img is required: $QEMU_IMG" >&2; exit 69; }
[[ -n "$MKISOFS" ]] && command -v "$MKISOFS" >/dev/null 2>&1 || { echo "genisoimage or mkisofs is required" >&2; exit 69; }
IMAGE="${FREEBSD_QCOW2:-}"
IMAGE_PART1="${FREEBSD_QCOW2_NBD_PART1:-}"; IMAGE_PART2="${FREEBSD_QCOW2_NBD_PART2:-}"
if [[ -n "$IMAGE_PART1" || -n "$IMAGE_PART2" ]]; then
  [[ -n "$IMAGE_PART1" && -n "$IMAGE_PART2" && -f "$IMAGE_PART1" && -f "$IMAGE_PART2" ]] || { echo "set both FREEBSD_QCOW2_NBD_PART1 and FREEBSD_QCOW2_NBD_PART2 to the split qcow2 files" >&2; exit 66; }
  [[ -z "$IMAGE" ]] || { echo "choose either FREEBSD_QCOW2 or the split NBD parts, not both" >&2; exit 64; }
  IMAGE_PART1="$(realpath -- "$IMAGE_PART1")"; IMAGE_PART2="$(realpath -- "$IMAGE_PART2")"
  NBD_PORT="${FREEBSD_QCOW2_NBD_PORT:-10809}"
  [[ "$NBD_PORT" =~ ^[1-9][0-9]*$ ]] || { echo "NBD port must be a positive integer" >&2; exit 64; }
  IMAGE="nbd://127.0.0.1:$NBD_PORT"
elif [[ -n "$IMAGE" && -f "$IMAGE" ]]; then
  IMAGE="$(realpath -- "$IMAGE")"
else
  echo "set FREEBSD_QCOW2 to the verified qcow2 image or provide both split NBD parts; see results/guest-image-source.md" >&2
  exit 66
fi
SSH_PORT="${FREEBSD_SSH_FORWARD_PORT:-2222}"; NFS_PORT="${FREEBSD_NFS_FORWARD_PORT:-2049}"; MOUNT_PORT="${FREEBSD_MOUNT_FORWARD_PORT:-20048}"
STARTUP_TIMEOUT="${STARTUP_TIMEOUT_SECONDS:-300}"
QEMU_MEMORY_MB="${FREEBSD_QEMU_MEMORY_MB:-2048}"; QEMU_SMP="${FREEBSD_QEMU_SMP:-2}"
for value in "$SSH_PORT" "$NFS_PORT" "$MOUNT_PORT" "$STARTUP_TIMEOUT" "$QEMU_MEMORY_MB" "$QEMU_SMP"; do [[ "$value" =~ ^[1-9][0-9]*$ ]] || { echo "ports, QEMU resources, and startup timeout must be positive integers" >&2; exit 64; }; done
[[ "$SSH_PORT" != "$NFS_PORT" && "$SSH_PORT" != "$MOUNT_PORT" && "$NFS_PORT" != "$MOUNT_PORT" ]] || { echo "host-forward ports must be distinct" >&2; exit 64; }
if [[ -e "$OUTDIR" ]]; then echo "output path must not already exist: $OUTDIR" >&2; exit 73; fi
mkdir -m 700 -p "$OUTDIR/.vm-runtime" || exit 73
VM_TMP="$OUTDIR/.vm-runtime"; PIDFILE="$VM_TMP/qemu.pid"; SSH_KEY="$VM_TMP/guest_key"; QEMU_PID=""; NBD_PID=""
cleanup() {
  [[ -n "$QEMU_PID" ]] && kill -TERM "$QEMU_PID" 2>/dev/null || true
  if [[ -f "$PIDFILE" ]]; then
    local pid="$(cat "$PIDFILE" 2>/dev/null || true)"
    for _ in {1..20}; do [[ -n "$pid" ]] && kill -0 "$pid" 2>/dev/null || break; sleep 0.25; done
    [[ -n "$pid" ]] && kill -KILL "$pid" 2>/dev/null || true
  fi
  [[ -n "$NBD_PID" ]] && kill -TERM "$NBD_PID" 2>/dev/null || true
  rm -rf -- "$VM_TMP"
}
trap cleanup EXIT INT TERM HUP
ssh-keygen -q -t ed25519 -N '' -f "$SSH_KEY" || exit 70
python3 "$ROOT/fuzz/prepare_guest_seed.py" "$SSH_KEY.pub" "$VM_TMP/nocloud" "$VM_TMP/nocloud.iso" --mkisofs "$MKISOFS" || exit 70
if [[ -n "$IMAGE_PART1" ]]; then
  [[ -f "$ROOT/fuzz/nbd_concat_server.py" ]] || { echo "split-image NBD server is missing: $ROOT/fuzz/nbd_concat_server.py" >&2; exit 66; }
  python3 "$ROOT/fuzz/nbd_concat_server.py" --port "$NBD_PORT" "$IMAGE_PART1" "$IMAGE_PART2" > "$OUTDIR/nbd-server.log" 2>&1 &
  NBD_PID=$!
  for _ in {1..50}; do
    kill -0 "$NBD_PID" 2>/dev/null || { echo "NBD image server exited; see nbd-server.log" >&2; exit 70; }
    if python3 - "$NBD_PORT" <<'PY'
import socket, sys
try:
    with socket.create_connection(("127.0.0.1", int(sys.argv[1])), timeout=0.25):
        pass
except OSError:
    raise SystemExit(1)
PY
    then break; fi
    sleep 0.1
  done
  [[ -n "$NBD_PID" ]] && kill -0 "$NBD_PID" 2>/dev/null || { echo "NBD image server did not become ready" >&2; exit 70; }
fi
"$QEMU_IMG" create -q -f qcow2 -F qcow2 -b "$IMAGE" "$VM_TMP/guest-overlay.qcow2" || exit 70
if [[ -n "$IMAGE_PART1" ]]; then
  IMAGE_SHA256="$(cat -- "$IMAGE_PART1" "$IMAGE_PART2" | sha256sum | awk '{print $1}')"
  printf 'image_layout=read-only split NBD backing\nimage_part1=%s\nimage_part2=%s\nimage_nbd_uri=%s\nimage_sha256=%s\nimage_source_xz_sha256=%s\n' "$IMAGE_PART1" "$IMAGE_PART2" "$IMAGE" "$IMAGE_SHA256" "${FREEBSD_QCOW2_XZ_SHA256:-not supplied}" > "$OUTDIR/run-parameters.txt"
else
  printf 'image_layout=single qcow2 file\nimage_sha256=%s\n' "$(sha256sum "$IMAGE" | awk '{print $1}')" > "$OUTDIR/run-parameters.txt"
fi
printf 'target=164\nmode=FreeBSD 15.0 NFSv3 GETATTR with DTrace FBT feedback; QEMU TCG guest\nduration_seconds=%s\nseed=%s\nseed_forwarding=Python random.Random seed\nqemu_memory_mb=%s\nqemu_smp=%s\nimage=%s\nstarted_utc=%s\n' "$DURATION" "$SEED" "$QEMU_MEMORY_MB" "$QEMU_SMP" "$IMAGE" "$(date -u +%FT%TZ)" >> "$OUTDIR/run-parameters.txt"
"$QEMU" -accel tcg -m "$QEMU_MEMORY_MB" -smp "$QEMU_SMP" -daemonize -pidfile "$PIDFILE" -display none -serial "file:$OUTDIR/guest-serial.log" -monitor none \
  -drive "file=$VM_TMP/guest-overlay.qcow2,if=virtio,format=qcow2" -drive "file=$VM_TMP/nocloud.iso,media=cdrom,readonly=on" \
  -netdev "user,id=net0,restrict=on,hostfwd=tcp:127.0.0.1:$SSH_PORT-:22,hostfwd=tcp:127.0.0.1:$NFS_PORT-:2049,hostfwd=tcp:127.0.0.1:$MOUNT_PORT-:20048" \
  -device virtio-net-pci,netdev=net0 || exit 70
QEMU_PID="$(cat "$PIDFILE" 2>/dev/null || true)"; [[ -n "$QEMU_PID" ]] || { echo "QEMU did not create its pidfile" >&2; exit 70; }
printf 'qemu_pid=%s\nssh_forward_port=%s\nnfs_forward_port=%s\nmount_forward_port=%s\n' "$QEMU_PID" "$SSH_PORT" "$NFS_PORT" "$MOUNT_PORT" >> "$OUTDIR/run-parameters.txt"
SSH_CMD=(ssh -i "$SSH_KEY" -p "$SSH_PORT" -o StrictHostKeyChecking=no -o UserKnownHostsFile=/dev/null -o ConnectTimeout=3 -o BatchMode=yes nfsfuzz@127.0.0.1)
deadline=$((SECONDS + STARTUP_TIMEOUT))
until "${SSH_CMD[@]}" true >/dev/null 2>&1; do
  if (( SECONDS >= deadline )) || ! kill -0 "$QEMU_PID" 2>/dev/null; then echo "FreeBSD guest SSH did not become ready; see guest-serial.log" >&2; printf '124\n' > "$OUTDIR/exit-code"; exit 124; fi
  sleep 2
done
export FREEBSD_NFS_SSH_KEY="$SSH_KEY" FREEBSD_NFS_SSH_PORT="$SSH_PORT"
FUZZER="$ROOT/fuzz/nfs_dtrace_fuzzer.py"
run_check() {
  local mode="$1" runs="$2" corpus="$3" log="$4" status
  set +e
  python3 "$FUZZER" --mode "$mode" --host 127.0.0.1 --nfs-port "$NFS_PORT" --mount-port "$MOUNT_PORT" --seed "$SEED" --duration "$DURATION" --runs "$runs" --corpus "$corpus" 2>&1 | tee "$log"
  status=${PIPESTATUS[0]}; set -e; printf '%s\n' "$status" > "${log%.log}.exit-code"; return "$status"
}
set -e
wait_for_nfs_mount() {
  local deadline=$((SECONDS + STARTUP_TIMEOUT)) attempt=0 status log
  while (( SECONDS < deadline )); do
    attempt=$((attempt + 1)); log="$OUTDIR/preflight-attempt-$(printf '%03d' "$attempt").log"
    if run_check smoke 1 "$OUTDIR/preflight-corpus" "$log"; then
      cp -- "$log" "$OUTDIR/preflight.log"
      printf '%s\n' "$attempt" > "$OUTDIR/preflight-attempts.txt"
      return 0
    else
      status=$?
      printf 'attempt=%s exit=%s\n' "$attempt" "$status" >> "$OUTDIR/preflight-retries.txt"
    fi
    sleep 2
  done
  [[ -n "${log:-}" && -f "$log" ]] && cp -- "$log" "$OUTDIR/preflight.log"
  printf '%s\n' "$attempt" > "$OUTDIR/preflight-attempts.txt"
  echo "NFSv3 MOUNT did not become ready within ${STARTUP_TIMEOUT}s; see preflight-attempt-*.log" >&2
  return 124
}
wait_for_nfs_mount || { status=$?; printf '%s\n' "$status" > "$OUTDIR/exit-code"; exit "$status"; }
run_check campaign 0 "$OUTDIR/corpus" "$OUTDIR/campaign.log" || { status=$?; printf '%s\n' "$status" > "$OUTDIR/exit-code"; exit "$status"; }
run_check replay 0 "$OUTDIR/corpus" "$OUTDIR/replay.log" || { status=$?; printf '%s\n' "$status" > "$OUTDIR/exit-code"; exit "$status"; }
run_check smoke 100 "$OUTDIR/post-smoke-corpus" "$OUTDIR/post-smoke.log" || { status=$?; printf '%s\n' "$status" > "$OUTDIR/exit-code"; exit "$status"; }
printf '0\n' > "$OUTDIR/exit-code"

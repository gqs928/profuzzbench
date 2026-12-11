#!/bin/sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
QEMU_BIN=${QEMU_BIN:-/usr/bin/qemu-system-x86_64}
if ! command -v "$QEMU_BIN" >/dev/null 2>&1; then
	printf 'QEMU executable not found: %s\n' "$QEMU_BIN" >&2
	exit 127
fi
LIO_DURATION=${LIO_DURATION:-1800}
LIO_SEED=${LIO_SEED:-166}
HOST_SHARE=${LIO_OUTDIR:-$ROOT/work}
exec "$QEMU_BIN" -machine q35 -accel tcg,thread=multi -cpu max \
	-m 2048 -smp 2 -nographic -monitor none -no-reboot \
	-kernel "$ROOT/work/kernel-build-lio/arch/x86/boot/bzImage" \
	-initrd "$ROOT/work/lio-initramfs.cpio.gz" \
	-append "console=ttyS0 panic=1 oops=panic panic_on_warn=1 kasan_multi_shot=1 lio_duration=$LIO_DURATION lio_seed=$LIO_SEED" \
	-netdev user,id=net0,hostfwd=tcp:127.0.0.1:3260-:3260 \
	-device virtio-net-pci,netdev=net0 \
	-virtfs local,path="$HOST_SHARE",mount_tag=hostshare,security_model=none,id=hostshare

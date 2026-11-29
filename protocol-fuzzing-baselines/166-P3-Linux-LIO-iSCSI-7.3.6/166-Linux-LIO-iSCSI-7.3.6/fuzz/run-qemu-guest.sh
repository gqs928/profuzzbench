#!/bin/sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
QEMU=$ROOT/../158-Linux-ksmbd-7.3.6/work/qemu-tcg
exec "$QEMU" -machine q35 -accel tcg,thread=multi -cpu max \
	-m 2048 -smp 2 -nographic -monitor none -no-reboot \
	-kernel "$ROOT/work/kernel-build-lio/arch/x86/boot/bzImage" \
	-initrd "$ROOT/work/lio-initramfs.cpio.gz" \
	-append 'console=ttyS0 panic=1 oops=panic panic_on_warn=1 kasan_multi_shot=1' \
	-netdev user,id=net0,hostfwd=tcp:127.0.0.1:3260-:3260 \
	-device virtio-net-pci,netdev=net0 \
	-virtfs local,path="$ROOT/work",mount_tag=hostshare,security_model=none,id=hostshare

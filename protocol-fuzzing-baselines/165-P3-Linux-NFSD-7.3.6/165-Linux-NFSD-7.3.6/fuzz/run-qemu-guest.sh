#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
QEMU_WRAPPER="$ROOT/../158-Linux-ksmbd-7.3.6/work/qemu-tcg"
MODE=${NFSD_MODE:-fuzz}
DURATION=${NFSD_DURATION:-1800}
SEED=${NFSD_SEED:-165}
HOST_SHARE=${NFSD_OUTDIR:-$ROOT/work}
exec "$QEMU_WRAPPER" -machine q35 -accel tcg,thread=multi -cpu max \
	-m 2048 -smp 2 -nographic -monitor none -no-reboot \
	-kernel "$ROOT/work/kernel-build-nfsd/arch/x86/boot/bzImage" \
	-initrd "$ROOT/work/nfsd-initramfs.cpio.gz" \
	-append "console=ttyS0 panic=1 oops=panic panic_on_warn=1 kasan_multi_shot=1 nfsd_mode=$MODE nfsd_duration=$DURATION nfsd_seed=$SEED" \
	-virtfs local,path="$HOST_SHARE",mount_tag=hostshare,security_model=none,id=hostshare

#!/bin/sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
OUT=$ROOT/work/initramfs-root
MOD=$ROOT/work/kernel-build-lio
BUSYBOX=/usr/bin/busybox

mkdir -p "$OUT/bin" "$OUT/lib" "$OUT/lib64" "$OUT/dev" "$OUT/proc" \
	"$OUT/sys" "$OUT/tmp" "$OUT/modules"
cp "$BUSYBOX" "$OUT/bin/busybox"
ln -sf busybox "$OUT/bin/sh"
cp -L /lib64/ld-linux-x86-64.so.2 "$OUT/lib64/ld-linux-x86-64.so.2"
ldd "$BUSYBOX" | awk '/=> \// {print $3} /^\// {print $1}' | while read -r lib; do
	case "$(basename "$lib")" in
		ld-linux*) cp -L "$lib" "$OUT/lib64/$(basename "$lib")" ;;
		*) cp -L "$lib" "$OUT/lib/$(basename "$lib")" ;;
	esac
done
cp "$MOD/drivers/target/target_core_mod.ko" "$OUT/modules/"
cp "$MOD/drivers/target/target_core_file.ko" "$OUT/modules/"
cp "$MOD/drivers/target/iscsi/iscsi_target_mod.ko" "$OUT/modules/"
cp "$ROOT/fuzz/guest-init.sh" "$OUT/init"
cp "$ROOT/work/kcov_iscsi_fuzzer" "$OUT/bin/kcov_iscsi_fuzzer"
chmod 0755 "$OUT/init"
(cd "$OUT" && find . -print | sort | /usr/bin/busybox cpio -o -H newc | gzip -1) \
	> "$ROOT/work/lio-initramfs.cpio.gz"
sha256sum "$ROOT/work/lio-initramfs.cpio.gz" > "$ROOT/work/lio-initramfs.cpio.gz.sha256"

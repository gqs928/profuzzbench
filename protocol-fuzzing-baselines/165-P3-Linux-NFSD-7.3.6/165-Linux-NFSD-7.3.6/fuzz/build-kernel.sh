#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
SRC="$ROOT/work/kernel-src"
OUT="$ROOT/work/kernel-build-nfsd"
SYSROOT="$ROOT/../166-Linux-LIO-iSCSI-7.3.6/work/sysroot"
"$SRC/scripts/config" --file "$OUT/.config" -m NFSD -e NFSD_V4 \
	-e NFSD_V3_ACL -e NFS_V3 -e NFS_V4 -e NFS_V4_1
make -C "$SRC" O="$OUT" ARCH=x86_64 \
	HOSTCFLAGS="-I$SYSROOT/usr/include -I$SYSROOT/usr/include/x86_64-linux-gnu" \
	HOSTLDFLAGS="-L$SYSROOT/usr/lib/x86_64-linux-gnu" olddefconfig
make -C "$SRC" O="$OUT" ARCH=x86_64 \
	HOSTCFLAGS="-I$SYSROOT/usr/include -I$SYSROOT/usr/include/x86_64-linux-gnu" \
	HOSTLDFLAGS="-L$SYSROOT/usr/lib/x86_64-linux-gnu" -j2 modules

gcc -O2 -static -Wall -Wextra -o "$ROOT/work/kcov_nfsd_fuzzer" \
	"$ROOT/fuzz/kcov_nfsd_fuzzer.c"
mkdir -p "$ROOT/work/initramfs-root"
cp -a "$ROOT/../166-Linux-LIO-iSCSI-7.3.6/work/initramfs-root/." \
	"$ROOT/work/initramfs-root"
cp "$OUT/fs/nfsd/nfsd.ko" "$ROOT/work/initramfs-root/modules/nfsd.ko"
cp "$ROOT/work/kcov_nfsd_fuzzer" "$ROOT/work/initramfs-root/bin/kcov_nfsd_fuzzer"
cp "$ROOT/fuzz/guest-init.sh" "$ROOT/work/initramfs-root/init"
mkdir -p "$ROOT/work/initramfs-root/usr/sbin"
cp /usr/sbin/rpcbind "$ROOT/work/initramfs-root/usr/sbin/rpcbind"
mkdir -p "$ROOT/work/initramfs-root/usr/bin"
cp /usr/bin/systemd-socket-activate "$ROOT/work/initramfs-root/usr/bin/systemd-socket-activate"
NFS_UTILS_ROOT="$ROOT/work/nfs-utils-root"
mkdir -p "$NFS_UTILS_ROOT"
dpkg-deb -x "$ROOT/upstream/nfs-kernel-server_2.8.3-1_amd64.deb" "$NFS_UTILS_ROOT"
dpkg-deb -x "$ROOT/upstream/libxml2_2.9.14+dfsg-1.3~deb12u6_amd64.deb" "$NFS_UTILS_ROOT"
cp "$NFS_UTILS_ROOT/usr/sbin/rpc.mountd" "$ROOT/work/initramfs-root/usr/sbin/rpc.mountd"
cp "$NFS_UTILS_ROOT/usr/sbin/exportfs" "$ROOT/work/initramfs-root/usr/sbin/exportfs"
mkdir -p "$ROOT/work/initramfs-root/etc"
cp /etc/netconfig "$ROOT/work/initramfs-root/etc/netconfig"
cp /etc/services "$ROOT/work/initramfs-root/etc/services"
cp /etc/hosts "$ROOT/work/initramfs-root/etc/hosts"
copy_runtime_libs() {
	local binary=$1
	shift
	LD_LIBRARY_PATH="$*" ldd "$binary" | awk '/=> \/|^\// { for (i = 1; i <= NF; i++) if ($i ~ /^\//) print $i }' | \
	while read -r lib; do
		local_path=$lib
		case "$lib" in
			"$NFS_UTILS_ROOT"/*) local_path=${lib#"$NFS_UTILS_ROOT"} ;;
		esac
		mkdir -p "$ROOT/work/initramfs-root$(dirname "$local_path")"
		cp -L "$lib" "$ROOT/work/initramfs-root$local_path"
	done
}
copy_runtime_libs /usr/sbin/rpcbind
copy_runtime_libs /usr/bin/systemd-socket-activate
copy_runtime_libs "$NFS_UTILS_ROOT/usr/sbin/rpc.mountd" "$NFS_UTILS_ROOT/usr/lib/x86_64-linux-gnu:/usr/lib/x86_64-linux-gnu"
copy_runtime_libs "$NFS_UTILS_ROOT/usr/sbin/exportfs" "$NFS_UTILS_ROOT/usr/lib/x86_64-linux-gnu:/usr/lib/x86_64-linux-gnu"
chmod 0755 "$ROOT/work/initramfs-root/init" "$ROOT/work/initramfs-root/bin/kcov_nfsd_fuzzer"
mkdir -p "$ROOT/work/nfsd-corpus"
(cd "$ROOT/work/initramfs-root" && find . -print0 | cpio --null -o --format=newc | gzip -1) \
	> "$ROOT/work/nfsd-initramfs.cpio.gz"
sha256sum "$ROOT/work/nfsd-initramfs.cpio.gz" > "$ROOT/work/nfsd-initramfs.cpio.gz.sha256"

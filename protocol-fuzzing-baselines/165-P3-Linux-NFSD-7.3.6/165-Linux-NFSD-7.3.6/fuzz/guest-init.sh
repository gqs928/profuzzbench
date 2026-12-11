#!/bin/sh
set -eu
export PATH=/bin:/sbin
/bin/busybox mount -t devtmpfs devtmpfs /dev
/bin/busybox mount -t proc proc /proc
/bin/busybox mount -t sysfs sysfs /sys
/bin/busybox mkdir -p /sys/kernel/debug /mnt/hostshare /proc/fs/nfsd
/bin/busybox mount -t debugfs debugfs /sys/kernel/debug
/bin/busybox mount -t configfs none /sys/kernel/config
/bin/busybox insmod /modules/nfsd.ko
/bin/busybox mount -t nfsd nfsd /proc/fs/nfsd
/bin/busybox mount -t 9p -o trans=virtio,version=9p2000.L hostshare /mnt/hostshare
/bin/busybox mkdir -p /run /var/lib/nfs /export
/bin/busybox touch /var/lib/nfs/rmtab
/bin/busybox printf '%s\n' '/export 127.0.0.1(rw,no_subtree_check,no_root_squash)' > /etc/exports
/bin/busybox printf 'nfsd seed file\n' > /export/seed.txt
/bin/busybox ip link set lo up
/bin/busybox echo -2 +3 -4 > /proc/fs/nfsd/versions
/bin/busybox echo udp 2049 > /proc/fs/nfsd/portlist
/bin/busybox echo tcp 2049 > /proc/fs/nfsd/portlist
/bin/busybox echo 2 > /proc/fs/nfsd/threads
/usr/sbin/rpcbind -w
/bin/busybox sleep 1
/usr/sbin/rpc.mountd -F -p 20048 >/dev/console 2>&1 &
/bin/busybox sleep 1
/usr/sbin/exportfs -ra
/bin/busybox cat /proc/fs/nfsd/exports >/dev/console 2>&1
/bin/busybox cat /proc/fs/nfsd/threads /proc/fs/nfsd/versions /proc/fs/nfsd/portlist >/dev/console
/bin/busybox netstat -ln >/dev/console 2>&1
echo NFSD_READY >/dev/console
mode=fuzz
duration=1800
seed=165
for arg in $(/bin/busybox cat /proc/cmdline); do
	case "$arg" in
		nfsd_mode=*) mode=${arg#*=} ;;
		nfsd_duration=*) duration=${arg#*=} ;;
		nfsd_seed=*) seed=${arg#*=} ;;
	esac
done
case "$mode" in
	probe) /bin/kcov_nfsd_fuzzer 5 >/dev/console 2>&1 ;;
	smoke) /bin/kcov_nfsd_fuzzer --smoke 100 >/dev/console 2>&1 ;;
	fuzz) /bin/kcov_nfsd_fuzzer "$duration" "$seed" >/dev/console 2>&1 ;;
	replay) /bin/kcov_nfsd_fuzzer --replay /mnt/hostshare/nfsd-corpus-final >/dev/console 2>&1 ;;
	*) echo "invalid NFSD mode: $mode" >/dev/console ;;
esac
/bin/busybox cat /proc/net/rpc/nfsd >/dev/console 2>&1
/bin/busybox poweroff -f
while :; do /bin/busybox sleep 60; done

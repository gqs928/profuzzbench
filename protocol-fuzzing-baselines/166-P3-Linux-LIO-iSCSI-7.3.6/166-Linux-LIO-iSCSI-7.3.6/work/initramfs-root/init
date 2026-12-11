#!/bin/sh
set -eu
export PATH=/bin:/sbin
/bin/busybox mount -t devtmpfs devtmpfs /dev
/bin/busybox mount -t proc proc /proc
/bin/busybox mount -t sysfs sysfs /sys
/bin/busybox mkdir -p /sys/kernel/config
/bin/busybox mount -t configfs none /sys/kernel/config
/bin/busybox mkdir -p /mnt/hostshare
/bin/busybox mount -t 9p -o trans=virtio,version=9p2000.L hostshare /mnt/hostshare
/bin/busybox ip link set eth0 up
/bin/busybox ip address add 10.0.2.15/24 dev eth0
/bin/busybox ip route add default via 10.0.2.2

/bin/busybox insmod /modules/target_core_mod.ko
/bin/busybox insmod /modules/target_core_file.ko
/bin/busybox insmod /modules/iscsi_target_mod.ko

/bin/busybox dd if=/dev/zero of=/tmp/lio-disk.img bs=1024 count=1024
CORE=/sys/kernel/config/target/core/fileio_0/disk
TARGET=/sys/kernel/config/target/iscsi/iqn.2026-11.local.codex:lio
/bin/busybox mkdir -p "$CORE"
/bin/busybox sh -c "echo fd_dev_name=/tmp/lio-disk.img > '$CORE/control'"
/bin/busybox sh -c "echo fd_dev_size=1048576 > '$CORE/control'"
/bin/busybox sh -c "echo 1 > '$CORE/enable'"

/bin/busybox mkdir -p "$TARGET/tpgt_1/lun/lun_0"
/bin/busybox ln -s "$CORE" "$TARGET/tpgt_1/lun/lun_0/data"
/bin/busybox sh -c "echo 0 > '$TARGET/tpgt_1/attrib/authentication'"
/bin/busybox sh -c "echo 1 > '$TARGET/tpgt_1/attrib/generate_node_acls'"
/bin/busybox sh -c "echo 0 > '$TARGET/tpgt_1/attrib/demo_mode_write_protect'"
/bin/busybox sh -c "echo 1 > '$TARGET/tpgt_1/enable'"
/bin/busybox mkdir -p "$TARGET/tpgt_1/np/0.0.0.0:3260"
/bin/busybox lsmod >/dev/console 2>&1

echo LIO_READY >/dev/console
duration=1800
seed=166
for arg in $(/bin/busybox cat /proc/cmdline); do
	case "$arg" in
		lio_duration=*) duration=${arg#*=} ;;
		lio_seed=*) seed=${arg#*=} ;;
	esac
done
/bin/kcov_iscsi_fuzzer "$duration" "$seed" >/dev/console 2>&1
/bin/busybox poweroff -f
while :; do /bin/busybox sleep 60; done

#!/usr/bin/env python3
"""Create a NoCloud seed ISO for a reproducible FreeBSD NFS guest."""

import argparse
import os
import subprocess


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("public_key")
    parser.add_argument("seed_dir")
    parser.add_argument("seed_iso")
    parser.add_argument("--mkisofs", default="genisoimage")
    args = parser.parse_args()
    with open(args.public_key, encoding="ascii") as source:
        public_key = source.read().strip()
    os.makedirs(args.seed_dir, exist_ok=True)
    user_data = f"""#cloud-config
users:
  - default
  - name: nfsfuzz
    groups: [wheel]
    shell: /bin/sh
    sudo: ALL=(ALL) NOPASSWD:ALL
    lock_passwd: true
    ssh_authorized_keys:
      - {public_key}
ssh_pwauth: false
write_files:
  - path: /etc/exports
    owner: root:wheel
    permissions: '0644'
    content: |
      /export -network 10.0.2.0 -mask 255.255.255.0 -maproot=root
  - path: /root/.ssh/authorized_keys
    owner: root:wheel
    permissions: '0600'
    content: |
      {public_key}
runcmd:
  - mkdir -p /export && chmod 0777 /export
  - echo freebsd-nfs-fuzz > /export/seed.txt
  - sysrc sshd_enable=YES rpcbind_enable=YES nfs_server_enable=YES mountd_enable=YES 'nfs_server_flags=-t' 'mountd_flags=-r -p 20048' nfs_reserved_port_only=NO 'kld_list+=dtraceall'
  - kldload dtraceall
  - chown root:wheel /dev/dtrace/dtrace && chmod 0660 /dev/dtrace/dtrace
  - service sshd start
  - service rpcbind start
  - service nfsd start
  - service mountd start
"""
    with open(os.path.join(args.seed_dir, "user-data"), "w", encoding="ascii") as out:
        out.write(user_data)
    with open(os.path.join(args.seed_dir, "meta-data"), "w", encoding="ascii") as out:
        out.write("instance-id: 164-freebsd-nfs\nlocal-hostname: freebsd-nfs\n")
    subprocess.run(
        [args.mkisofs, "-quiet", "-output", args.seed_iso, "-volid", "CIDATA", "-joliet", "-rock", args.seed_dir],
        check=True,
    )
    print(f"NOCLOUD_SEED iso={args.seed_iso}")


if __name__ == "__main__":
    main()

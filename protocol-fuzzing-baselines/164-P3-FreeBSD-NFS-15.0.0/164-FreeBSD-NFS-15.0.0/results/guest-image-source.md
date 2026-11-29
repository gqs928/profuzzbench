# FreeBSD 15.0 guest image check

- Official image: `FreeBSD-15.0-RELEASE-amd64-BASIC-CLOUDINIT-ufs.qcow2.xz`
- Source: `https://download.freebsd.org/releases/VM-IMAGES/15.0-RELEASE/amd64/Latest/`
- Published size: 655,333,532 bytes
- SHA-256 published in `CHECKSUM.SHA256`: `7b70f210fa737c53c911f6298e5640f19ae692fbf457dd26dae6f1bfd7a709b8`
- Transfer: `ftp.lysator.liu.se` completed 655,333,532 bytes; the xz SHA-256 matched the published value and `xz -t` passed.
- Expanded image size: 2,628,714,496 bytes. It was decompressed as sparse files split across `/dev/shm` and `/tmp` and served through `fuzz/nbd_concat_server.py`, avoiding a single writable file larger than either filesystem.
- Environment: QEMU 11.1.2 TCG available; no `/dev/kvm`.
- Boot automation: a NoCloud ISO provisions the NFS export, SSH access, `dtraceall`, and group-readable DTrace device. QEMU user networking keeps hostfwd access while disabling guest egress, avoiding a slow first-boot update check.
- Outcome: the complete campaign, final corpus replay, and post-run smoke are documented in the adjacent result logs and `../ACCEPTANCE.md`.

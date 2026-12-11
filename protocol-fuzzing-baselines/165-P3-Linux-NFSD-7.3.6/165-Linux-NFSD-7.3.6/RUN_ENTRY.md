# Unified run entry — 165

Run `./run.sh OUTDIR DURATION_SECONDS SEED`. The wrapper uses the packaged Linux 7.3.6 KCOV/KASAN kernel and initramfs, starts a rootless QEMU TCG guest, and saves its console log, parameters, exit code, and generated NFS corpus under `OUTDIR`.

The seed controls the harness PRNG. The profile exercises NFSv3 GETATTR after obtaining a real MOUNT filehandle; it does not cover NFSv4 or the full NFS operation set. Use `./fuzz/build-kernel.sh` only when the packaged kernel or initramfs is missing or stale. Existing formal-run findings and scope remain documented in `ACCEPTANCE.md`.

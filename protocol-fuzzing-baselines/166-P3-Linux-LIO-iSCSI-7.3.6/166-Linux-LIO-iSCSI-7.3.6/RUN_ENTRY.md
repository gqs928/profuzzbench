# Unified run entry — 166

Run `./run.sh OUTDIR DURATION_SECONDS SEED`. The wrapper starts the packaged Linux 7.3.6 KCOV/KASAN guest, a local iSCSI TCP relay, and the initial Login Request parser campaign. It defaults to `/usr/bin/qemu-system-x86_64`; set `QEMU_BIN` to select another installed QEMU. Guest corpus, console log, relay log, parameters, and exit code are saved under `OUTDIR`; the guest powers off after the requested duration.

The seed controls the harness PRNG. The profile covers Login parsing and negotiation only; it does not cover an established session, authentication continuation, or SCSI command PDUs. Build the kernel and initramfs with `./fuzz/build-kernel.sh` and `./fuzz/make-initramfs.sh` only when the packaged assets are missing or stale. Existing findings and scope are recorded in `ACCEPTANCE.md`.

The unified entry was verified on 2026-12-08 with system QEMU 11.1.3. A bundled QEMU wrapper may fail during DSO startup on some hosts; choose an installed binary with `QEMU_BIN=/path/to/qemu-system-x86_64`. The verified short-run logs are in `results/direct-entry-short-20261208-system-qemu-r2/`.

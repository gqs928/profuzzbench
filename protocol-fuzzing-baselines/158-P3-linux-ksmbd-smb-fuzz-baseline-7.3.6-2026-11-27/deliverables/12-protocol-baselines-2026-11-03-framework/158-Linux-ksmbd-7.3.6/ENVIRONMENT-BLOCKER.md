# Resolved environment constraint

The original host had no `/dev/kvm`, readable host kernel config, or Docker daemon. The item was completed without those facilities by building Linux 7.3.6 with KCOV/KASAN and running it under rootless QEMU 11.1.2 TCG with a 9P guest root.

The original host limitations were worked around with rootless QEMU TCG. All 41 final-corpus programs were replayed in an auxiliary guest, and a post-run SMB2 NEGOTIATE smoke succeeded. See `ACCEPTANCE.md` and `results/` for evidence.

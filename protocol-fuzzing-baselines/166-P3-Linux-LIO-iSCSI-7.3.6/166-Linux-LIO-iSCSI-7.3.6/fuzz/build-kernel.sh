#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
SRC="$ROOT/work/kernel-src"
OUT="$ROOT/work/kernel-build-lio"
ln -sfn "$SRC" "$OUT/source"
make -C "$SRC" O="$OUT" ARCH=x86_64 \
  HOSTCFLAGS="-I$ROOT/work/sysroot/usr/include -I$ROOT/work/sysroot/usr/include/x86_64-linux-gnu" \
  HOSTLDFLAGS="-L$ROOT/work/sysroot/usr/lib/x86_64-linux-gnu" -j2

#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
SRC="$ROOT/source"
command -v autoconf >/dev/null; command -v automake >/dev/null; command -v bison >/dev/null; command -v flex >/dev/null; command -v gcc >/dev/null; command -v make >/dev/null
if [[ ! -d "$SRC/proto/bgp" ]]; then mkdir -p "$SRC"; tar -xzf "$ROOT/bird-2.17.1.tar.gz" --strip-components=1 -C "$SRC"; fi
(cd "$SRC" && autoreconf -fi && ./configure --disable-client && make -j"${JOBS:-2}" VERSION=2.17.1)
mkdir -p "$ROOT/build"
install -m 0755 "$SRC/bird" "$ROOT/build/bird"
"$ROOT/build/bird" --version | head -n 1

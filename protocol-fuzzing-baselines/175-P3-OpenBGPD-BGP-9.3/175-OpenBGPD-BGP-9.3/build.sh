#!/usr/bin/env bash
set -euo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
WORK="$ROOT/build/work"
mkdir -p "$ROOT/build"
if [[ -e "$WORK" ]]; then
  echo "build workspace already exists: $WORK" >&2
  exit 2
fi
mkdir -p "$WORK"
tar -xzf "$ROOT/source/openbgpd-9.3.tar.gz" -C "$WORK" --strip-components=1
cd "$WORK"
patch -p1 < "$ROOT/userns-setgroups.patch"
./configure --prefix="$ROOT/build/install" --with-privsep-user=root
make -j"${JOBS:-2}" 'YACC=bison -y'
install -m 0755 src/bgpd/bgpd "$ROOT/build/bgpd"
"$ROOT/build/bgpd" -V

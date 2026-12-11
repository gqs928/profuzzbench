#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
SRC="$ROOT/tools/aflnet-src"
python3 - "$SRC" <<'PYREBUILD'
from pathlib import Path
import shutil, sys
p = Path(sys.argv[1])
if p.exists(): shutil.rmtree(p)
p.mkdir(parents=True)
PYREBUILD
tar -xzf "$ROOT/aflnet-0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732.tar.gz" -C "$SRC"
sed -i 's/\r$//' "$SRC/Makefile" "$SRC/afl-fuzz.c" "$SRC/aflnet.c" "$SRC/aflnet.h"
patch --batch -p1 -d "$SRC" < "$ROOT/aflnet-bgp-support.patch"
cp "$ROOT/graphviz_stub.c" "$ROOT/graphviz_stub.h" "$SRC/"
python3 "$ROOT/prepare-headless-aflnet.py" "$SRC"
AFL_NO_X86=1 make -C "$SRC" -j"${JOBS:-2}" afl-fuzz aflnet-replay > "$ROOT/build-aflnet.log" 2>&1
install -m 0755 "$SRC/afl-fuzz" "$ROOT/tools/aflnet/afl-fuzz"
install -m 0755 "$SRC/aflnet-replay" "$ROOT/tools/aflnet/aflnet-replay"
sha256sum "$ROOT/tools/aflnet/afl-fuzz" "$ROOT/tools/aflnet/aflnet-replay" > "$ROOT/tools/aflnet/SHA256SUMS"

#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
OUT=${1:?usage: bash package.sh /path/to/delivery.zip}
python3 - "$ROOT" "$OUT" <<'PY'
from pathlib import Path
from zipfile import ZIP_DEFLATED, ZipFile
import os
import sys

root = Path(sys.argv[1]).resolve()
out = Path(sys.argv[2]).resolve()
tmp = out.with_name(out.name + ".tmp")
out.parent.mkdir(parents=True, exist_ok=True)
if tmp.exists():
    tmp.unlink()
with ZipFile(tmp, "w", compression=ZIP_DEFLATED, compresslevel=6, allowZip64=True) as archive:
    for path in sorted(root.rglob("*")):
        relative = path.relative_to(root)
        if not path.is_file() or relative.parts[0] in {"build", "__pycache__"}:
            continue
        if path.suffix == ".pyc" or "__pycache__" in relative.parts:
            continue
        archive.write(path, relative.as_posix())
with ZipFile(tmp) as archive:
    bad = archive.testzip()
    if bad:
        raise SystemExit(f"CRC failure: {bad}")
    members = len(archive.namelist())
os.replace(tmp, out)
print(f"PACKAGED {out} members={members} bytes={out.stat().st_size}")
PY

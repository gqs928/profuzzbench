#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
BUILD_ROOT=${IMPACKET_SMB_BUILD_ROOT:-$ROOT/build-direct-smb}
VENV=$BUILD_ROOT/venv
SRC=$BUILD_ROOT/source/impacket-0.13.1
EXPECTED=ed91c802b6beff6546afd2262942bc1a188b4671fb91ec751d46a1d66d28c2cf
ARCHIVE=$ROOT/source/impacket-0.13.1.tar.gz

mkdir -p "$BUILD_ROOT/source"
echo "$EXPECTED  $ARCHIVE" | sha256sum -c -
if [[ ! -d "$SRC" ]]; then
  tar -xzf "$ARCHIVE" -C "$BUILD_ROOT/source"
fi
if [[ ! -x "$VENV/bin/python" ]]; then
  python3 -m venv --system-site-packages "$VENV"
fi
"$VENV/bin/pip" install --no-index --no-deps \
  "$ROOT/source/wheels/atheris-3.1.0-cp313-cp313-manylinux2014_x86_64.manylinux_2_17_x86_64.whl" \
  "$ROOT/source/wheels/six-1.17.0-py2.py3-none-any.whl"
PYTHONPATH="$ROOT/vendor:$SRC" "$VENV/bin/python" - <<'PY'
import atheris
from importlib.metadata import version
from impacket.smbserver import SimpleSMBServer
from pathlib import Path
for line in Path("requirements.direct.lock").read_text().splitlines():
    name, expected = line.split("==", 1)
    actual = version(name)
    if actual != expected:
        raise SystemExit(f"dependency mismatch: {name} {actual} != {expected}")
if version("pycryptodomex") != "3.20.0":
    raise SystemExit("vendored PyCryptodomeX runtime version mismatch")
print("Atheris 3.1.0:", atheris.__file__)
print("Impacket SMB server:", SimpleSMBServer.__module__)
PY
(
  cd "$ROOT"
  find . -type f ! -path './results/*' ! -path './build-direct-smb/*' \
    ! -path './build-logs/*' -print0 | sort -z | xargs -0 sha256sum \
    > build-logs/direct-smb-build-inputs.sha256
)
printf 'venv=%s\nsource=%s\n' "$VENV" "$EXPECTED"

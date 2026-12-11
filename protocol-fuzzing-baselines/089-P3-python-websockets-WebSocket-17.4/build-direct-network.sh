#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
cd "$ROOT"
BUILD="$ROOT/network-build"
check() { [[ "$(sha256sum "$1" | awk '{print $1}')" == "$2" ]] || { echo "SHA-256 mismatch: $1" >&2; exit 1; }; }
check source/websockets-17.4.tar.gz 09d3939b70df0c8ad2da145ebd50978bccaee1d565e838b0e7921a34d38571eb
check artifacts/wheels/atheris-3.1.0-cp314-cp314-manylinux2014_x86_64.manylinux_2_17_x86_64.whl 315a0b5c819852b1ffe1ca72efc389c7724881f2c33e4aacb8c6bcec49bd5011
check network-build/python314-pkgs/libpython3.14-minimal_3.14.10-1_amd64.deb a59bb22e16dde6f441b892cdfd058dd93d8149cf437a31d8985dcca3cf407367
check network-build/python314-pkgs/libpython3.14-stdlib_3.14.10-1_amd64.deb 0af595928d7a49c12fe33d5667da95dc2fa9868e1a9a00625428074d3b3d458a
check network-build/python314-pkgs/python3.14-minimal_3.14.10-1_amd64.deb a23204aa66be03a9ad427367e75ee2142c60685c8c229bcde0bdde8b421cefb8
check network-build/python314-pkgs/python3.14_3.14.10-1_amd64.deb 96f4d045aeb704d72ed40c0c37099d5035b57d2095f3c9e42ab103344cad05f8
mkdir -p "$BUILD/python314-root" "$BUILD/site-packages" "$BUILD/websockets-source"
for deb in "$BUILD"/python314-pkgs/*.deb; do
  [[ -f "$deb" ]] || { echo 'missing pinned Python 3.14 runtime packages' >&2; exit 1; }
  dpkg-deb -x "$deb" "$BUILD/python314-root"
done
PYTHON="$BUILD/python314-root/usr/bin/python3.14"
[[ -x "$PYTHON" ]] || { echo 'Python 3.14 runtime extraction failed' >&2; exit 1; }
if [[ ! -f "$BUILD/websockets-source/src/websockets/server.py" ]]; then
  tar -xzf source/websockets-17.4.tar.gz -C "$BUILD/websockets-source" --strip-components=1
fi
unzip -oq artifacts/wheels/atheris-3.1.0-cp314-cp314-manylinux2014_x86_64.manylinux_2_17_x86_64.whl -d "$BUILD/site-packages"
export PYTHONPATH="$BUILD/site-packages:$BUILD/websockets-source/src"
"$PYTHON" - <<'PY'
import atheris, websockets
assert websockets.__version__ == '17.4', websockets.__version__
print('websockets', websockets.__version__, 'Atheris 3.1.0')
PY
sha256sum harness/fuzz_server_network.py "$BUILD/python314-root/usr/bin/python3.14" \
  artifacts/wheels/atheris-3.1.0-cp314-cp314-manylinux2014_x86_64.manylinux_2_17_x86_64.whl \
  > "$BUILD/binaries.sha256"
printf 'Python=3.14.10\nwebsockets=17.4\nAtheris=3.1.0\n' > "$BUILD/build-lock.txt"
echo 'websockets loopback TCP server fuzzer runtime prepared.'

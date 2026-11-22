#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
cd "$ROOT"
chmod +x harness/fuzz_frames.py
actual=$(sha256sum source/websockets-17.4.tar.gz | awk '{print $1}')
[[ "$actual" == 09d3939b70df0c8ad2da145ebd50978bccaee1d565e838b0e7921a34d38571eb ]] || { echo 'websockets source SHA-256 mismatch' >&2; exit 1; }
rm -rf build
mkdir -p build/pip-wheelhouse build/source build/bin
tar -xzf source/websockets-17.4.tar.gz -C build/source
python3 -m venv build/venv
build/venv/bin/python -m pip download --require-hashes --only-binary=:all: --no-deps -r requirements-fuzz.txt -d build/pip-wheelhouse
build/venv/bin/python -m pip install --require-hashes --no-deps --no-index --find-links build/pip-wheelhouse -r requirements-fuzz.txt
export PYTHONPATH="$ROOT/build/source/websockets-17.4/src"
build/venv/bin/python - <<'PY'
import websockets
assert websockets.__version__ == "17.4", websockets.__version__
print("websockets", websockets.__version__)
PY
build/venv/bin/python prepare-seeds.py
build/venv/bin/python prepare-seeds.py --verify
mkdir -p build/smoke-corpus build/smoke-artifacts
while IFS= read -r seed; do cp "seeds/$seed" build/smoke-corpus/; done < <(build/venv/bin/python -c 'import json; print("\n".join(x["file"] for x in json.load(open("seeds-manifest.json"))["seeds"]))')
build/venv/bin/python harness/fuzz_frames.py -runs=1000 -artifact_prefix=build/smoke-artifacts/ build/smoke-corpus > build/smoke.log 2>&1
grep -q 'Done 1000 runs' build/smoke.log
build/venv/bin/python prepare-seeds.py --verify
cp build/source/websockets-17.4/src/websockets/frames.py harness/frames-17.4.py
mkdir -p artifacts/wheels
cp build/pip-wheelhouse/atheris-3.1.0-*.whl artifacts/wheels/
{
  printf 'websockets=17.4\nAtheris=3.1.0\n'
  . /etc/os-release
  printf 'os=%s version=%s architecture=%s\n' "$NAME" "$VERSION_ID" "$(dpkg --print-architecture)"
  build/venv/bin/python --version
  build/venv/bin/python -m pip show atheris | grep -E '^(Name|Version|Location):'
  dpkg-query -W -f='${binary:Package}\t${Version}\n' ca-certificates python3 python3-pip python3-venv
  sha256sum build/pip-wheelhouse/*
} > build/build-lock.txt
sha256sum source/websockets-17.4.tar.gz build/pip-wheelhouse/* harness/fuzz_frames.py harness/frames-17.4.py > build/binaries.sha256
echo 'websockets 17.4/Atheris 3.1.0 parser harness built and 1,000-input smoke PASS.'

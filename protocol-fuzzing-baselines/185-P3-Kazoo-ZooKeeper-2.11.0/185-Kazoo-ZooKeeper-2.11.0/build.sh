#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
SOURCE="$ROOT/build/source"
mkdir -p "$ROOT/build"
if [[ ! -f "$SOURCE/kazoo/protocol/serialization.py" ]]; then
  mkdir -p "$SOURCE"
  tar -xzf "$ROOT/upstream/kazoo-2.11.0.tar.gz" -C "$SOURCE" --strip-components=1
fi
PIP_ARGS=(--disable-pip-version-check --only-binary=:all: --target "$ROOT/build/atheris")
if [[ -n "${ATHERIS_WHEEL_DIR:-}" ]]; then
  PIP_ARGS+=(--no-index --find-links "$ATHERIS_WHEEL_DIR")
fi
python3.13 -m pip install "${PIP_ARGS[@]}" -r "$ROOT/requirements-atheris.txt"
PYTHONPATH="$ROOT/build/atheris:$SOURCE" python3.13 -c 'import atheris; from kazoo.protocol import serialization; print("Kazoo and Atheris import passed")'

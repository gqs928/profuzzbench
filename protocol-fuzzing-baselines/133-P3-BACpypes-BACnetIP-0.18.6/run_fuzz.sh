#!/bin/sh
set -eu
cd "$(dirname "$0")"
export PYTHONPATH="$(pwd)/support:$(pwd)/source/py34:/tmp/bacpypes-atheris-target${PYTHONPATH:+:$PYTHONPATH}"
exec python3.13 "$(pwd)/direct_udp_target.py" "$@"

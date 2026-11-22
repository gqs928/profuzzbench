#!/usr/bin/env bash
set -euo pipefail
cd /tmp/chrony-src
make -f Makefile -f /opt/benchmark/fuzzer-target.mk -j2 benchmark-fuzzer benchmark-replay

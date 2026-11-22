#!/bin/sh
set -eu

if [ "$#" -gt 1 ]; then
    echo "usage: run-replay.sh [CORPUS_DIRECTORY]" >&2
    exit 2
fi
corpus_dir=${1:-/opt/go-diameter-benchmark/seeds/corpus}
cd /opt/go-diameter-benchmark/source
DIAMETER_REPLAY_DIR="$corpus_dir" GOMAXPROCS=1 GOCACHE=/tmp/go-diameter-gocache \
    go test ./benchmarkfuzz -run='^TestReplayCorpus$' -count=1 -v

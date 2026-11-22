#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")" && pwd)"
IMAGE="codex-lib60870-c-2.4.1:2026-11-20"
RESULTS="$ROOT/results"
mkdir -p "$RESULTS/build"

case "${1:-}" in
  build)
    docker build --pull -t "$IMAGE" "$ROOT" 2>&1 | tee "$RESULTS/build/docker-build.log"
    docker image inspect "$IMAGE" > "$RESULTS/build/container-image.json"
    docker image inspect "$IMAGE" --format 'image={{.Id}} created={{.Created}} digests={{json .RepoDigests}}' > "$RESULTS/build/container-image-summary.txt"
    docker version --format 'client={{.Client.Version}} server={{.Server.Version}}' > "$RESULTS/build/docker-version.txt"
    docker run --rm --network none --entrypoint /bin/bash "$IMAGE" -c \
      'clang --version; cmake --version; dpkg-query -W clang clang-18 cmake libclang-rt-18-dev make python3; sha256sum /usr/local/bin/fuzz_asdu' \
      > "$RESULTS/build/build-lock.txt"
    printf 'fuzz_instrumentation=libFuzzer coverage + ASan + UBSan\nubsan_exclusion=only -fsanitize=function for cs101_information_objects.c, due upstream VFT destructor casts\n' \
      >> "$RESULTS/build/build-lock.txt"
    ;;
  preflight|formal)
    if ! docker image inspect "$IMAGE" >/dev/null 2>&1; then
      "$0" build
    fi
    case "$1" in
      preflight) OUT="$RESULTS/preflight-60s" ;;
      formal) OUT="$RESULTS/formal" ;;
    esac
    if [ -e "$OUT" ]; then
      echo "results already exist: $OUT" >&2
      exit 2
    fi
    mkdir -p "$OUT"
    docker run --rm --network none --cpus=1 --memory=4g --pids-limit=256 \
      --read-only --tmpfs /tmp:rw,size=512m \
      --user "$(id -u):$(id -g)" \
      --volume "$RESULTS:/results:rw" "$IMAGE" "$1"
    ;;
  cleanup)
    docker image rm "$IMAGE"
    docker image prune -f
    docker builder prune -af
    docker system df
    ;;
  *)
    echo "usage: $0 build|preflight|formal|cleanup" >&2
    exit 2
    ;;
esac

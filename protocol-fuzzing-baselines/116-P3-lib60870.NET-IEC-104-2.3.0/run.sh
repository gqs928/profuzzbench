#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")" && pwd)"
IMAGE="codex-lib60870-dotnet-2.3.0:2026-11-20"
RESULTS="$ROOT/results"
mkdir -p "$RESULTS/build"

case "${1:-}" in
  build)
    ATTEMPT_COUNT="$(find "$RESULTS/build" -maxdepth 1 -name 'docker-build-attempt-*.log' -type f | wc -l)"
    ATTEMPT_NUMBER=$((ATTEMPT_COUNT + 1))
    ATTEMPT_LOG="$RESULTS/build/docker-build-attempt-$(printf '%02d' "$ATTEMPT_NUMBER").log"
    docker build --pull -t "$IMAGE" "$ROOT" 2>&1 | tee "$ATTEMPT_LOG" | tee "$RESULTS/build/docker-build.log"
    docker image inspect "$IMAGE" > "$RESULTS/build/container-image.json"
    docker image inspect "$IMAGE" --format 'image={{.Id}} created={{.Created}} digests={{json .RepoDigests}}' > "$RESULTS/build/container-image-summary.txt"
    docker image inspect mcr.microsoft.com/dotnet/sdk:8.0 --format 'base_image={{.Id}} digests={{json .RepoDigests}}' > "$RESULTS/build/base-image-summary.txt"
    docker version --format 'client={{.Client.Version}} server={{.Server.Version}}' > "$RESULTS/build/docker-version.txt"
    ;;
  preflight|formal)
    if ! docker image inspect "$IMAGE" >/dev/null 2>&1; then
      "$0" build
    fi
    if [ "$1" = preflight ]; then OUT=preflight-60s; else OUT=formal; fi
    mkdir -p "$RESULTS"
    docker run --rm --network none --cpus=1 --memory=4g --pids-limit=256 \
      --read-only --tmpfs /tmp:rw,size=512m --env DOTNET_CLI_HOME=/tmp/dotnet-home --env HOME=/tmp/home \
      --user "$(id -u):$(id -g)" --volume "$RESULTS:/results:rw" "$IMAGE" "$1"
    ;;
  cleanup)
    docker image rm "$IMAGE" mcr.microsoft.com/dotnet/sdk:8.0
    docker image prune -f
    docker builder prune -af
    docker system df
    ;;
  *)
    echo "usage: $0 build|preflight|formal|cleanup" >&2
    exit 2
    ;;
esac

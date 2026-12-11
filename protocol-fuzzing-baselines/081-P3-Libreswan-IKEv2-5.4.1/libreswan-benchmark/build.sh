#!/usr/bin/env bash
set -Eeuo pipefail

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
IMAGE_TAG=${IMAGE_TAG:-codex-libreswan-5.4.1:run-entry-20261205}
apt_mirror=${UBUNTU_MIRROR:-http://archive.ubuntu.com/ubuntu}
docker build --network "${DOCKER_BUILD_NETWORK:-host}" --build-arg "UBUNTU_MIRROR=$apt_mirror" --file "$ROOT/Dockerfile" --tag "$IMAGE_TAG" "$ROOT"

#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
NETOPEER2_SECURITY_CDN_IPV4=${NETOPEER2_SECURITY_CDN_IPV4:-185.125.190.82}
PINNED_BASE_DIGEST=sha256:fe81560990fae86dc4743202b2cb4d3df98d0bcf949173cecef15ce1127ef852
UBUNTU_BASE_IMAGE=${NETOPEER2_UBUNTU_BASE_IMAGE:-ubuntu:24.04@${PINNED_BASE_DIGEST}}
if [[ "$UBUNTU_BASE_IMAGE" != *@${PINNED_BASE_DIGEST} ]]; then
  echo "base image must retain locked digest ${PINNED_BASE_DIGEST}" >&2
  exit 2
fi
docker build --build-arg "UBUNTU_BASE_IMAGE=${UBUNTU_BASE_IMAGE}" \
  --add-host="security.ubuntu.com:${NETOPEER2_SECURITY_CDN_IPV4}" \
  -t "$(cat "$ROOT/configs/image-tag.txt")" "$ROOT"

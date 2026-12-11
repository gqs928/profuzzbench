#!/usr/bin/env bash
set -euo pipefail

ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
IMAGE=${IMAGE:-freeradius-tacacs-v4-development:2a193ce}
DURATION=${1:-1800}
RESULTS=${2:-"${ROOT}/results/run-$(date -u +%Y%m%dT%H%M%SZ)"}
SEED=${3:-1}
mkdir -p "${RESULTS}"
RESULTS=$(cd "${RESULTS}" && pwd)
if [[ -n "$(find "${RESULTS}" -mindepth 1 -maxdepth 1 -print -quit)" ]]; then
	 echo "results directory is not empty: ${RESULTS}" >&2
	 exit 2
fi
if [[ ${SKIP_BUILD:-0} != 1 ]]; then
  docker build -f "${ROOT}/Dockerfile" -t "${IMAGE}" "${ROOT}"
fi
docker run --rm --cpus=1 --memory=4g --network=none \
  -v "${RESULTS}:/results" "${IMAGE}" "${DURATION}" "${SEED}"

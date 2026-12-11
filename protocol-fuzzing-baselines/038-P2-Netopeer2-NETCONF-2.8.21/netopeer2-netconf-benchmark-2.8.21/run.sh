#!/usr/bin/env bash
set -Eeuo pipefail
ROOT=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)

usage() {
  echo "usage: $0 OUTDIR DURATION_SECONDS SEED" >&2
}

validate_args() {
  [[ $# -eq 3 ]] || { usage; exit 2; }
  [[ $2 =~ ^[1-9][0-9]*$ ]] || { echo "duration must be a positive integer in seconds" >&2; exit 2; }
  [[ $3 =~ ^[0-9]+$ ]] || { echo "seed must be a non-negative integer" >&2; exit 2; }
}

run_in_container() {
  validate_args "$@"
  local outdir=$1 duration=$2 seed=$3 status=0
  mkdir -p "$outdir"
  outdir=$(cd -- "$outdir" && pwd)
  [[ -z $(find "$outdir" -mindepth 1 -maxdepth 1 -print -quit) ]] || {
    echo "output directory must be empty: $outdir" >&2
    exit 2
  }
  set +e
  AFLNET_SEED=$seed "$ROOT/fuzz.sh" "$outdir" "$duration"
  status=$?
  set -e
  printf 'requested_duration_seconds=%s\naflnet_seed=%s\ntarget=%s\n' \
    "$duration" "$seed" "netopeer2-netconf-benchmark" >"$outdir/run-parameters.txt"
  exit "$status"
}

run_on_host() {
  validate_args "$@"
  local outdir=$1 duration=$2 seed=$3 image_tag container_name container_out run_rc smoke_log
  mkdir -p "$outdir"
  outdir=$(cd -- "$outdir" && pwd)
  [[ -z $(find "$outdir" -mindepth 1 -maxdepth 1 -print -quit) ]] || {
    echo "output directory must be empty: $outdir" >&2
    exit 2
  }

  image_tag=$(<"$ROOT/configs/image-tag.txt")
  container_name=${NETOPEER2_CONTAINER_NAME:-netopeer2-netconf-2821-patched}
  active_outdir=$outdir
  if docker container inspect "$container_name" >/dev/null 2>&1; then
    echo "container $container_name already exists; remove it or set NETOPEER2_CONTAINER_NAME" >&2
    exit 2
  fi
  if ! docker image inspect "$image_tag" >/dev/null 2>&1; then
    "$ROOT/build-image.sh"
  fi

  container_out=/results/out
  smoke_log=$(mktemp "${TMPDIR:-/tmp}/netopeer2-smoke.XXXXXX")
  docker run -d --name "$container_name" \
    --mount "type=bind,src=$outdir,dst=$container_out" \
    "$image_tag" >/dev/null
  container_started=1
  docker cp "$ROOT/run.sh" "$container_name:/opt/benchmark/run-host-entrypoint.sh" >/dev/null
  docker cp "$ROOT/fuzz.sh" "$container_name:/opt/benchmark/fuzz.sh" >/dev/null
  docker exec "$container_name" bash /opt/benchmark/server.sh
  docker exec "$container_name" python3 /opt/benchmark/protocol_smoke.py | tee "$smoke_log"

  docker exec -d "$container_name" bash -c '
    set +e
    NETOPEER2_RUN_MODE=container bash /opt/benchmark/run-host-entrypoint.sh "$1" "$2" "$3"
    status=$?
    chown -R "$4:$5" "$1" 2>/dev/null || true
    printf "%s\\n" "$status" >"$1/wrapper-exit-status.txt.tmp"
    mv -f "$1/wrapper-exit-status.txt.tmp" "$1/wrapper-exit-status.txt"
    exit "$status"
  ' _ "$container_out" "$duration" "$seed" "$(id -u)" "$(id -g)"

  while [[ ! -f "$outdir/wrapper-exit-status.txt" ]]; do
    if [[ $(docker inspect -f '{{.State.Running}}' "$container_name" 2>/dev/null || true) != true ]]; then
      echo "benchmark container exited before writing wrapper-exit-status.txt" >&2
      docker logs --tail 100 "$container_name" >&2 || true
      exit 1
    fi
    sleep 1
  done
  read -r run_rc <"$outdir/wrapper-exit-status.txt"
  [[ $run_rc =~ ^[0-9]+$ ]] || { echo "invalid wrapper exit status: $run_rc" >&2; exit 1; }
  cp "$smoke_log" "$outdir/entrypoint-protocol-smoke.txt"
  rm -f "$smoke_log"
  return "$run_rc"
}

cleanup_container() {
  [[ -z ${smoke_log:-} ]] || rm -f "$smoke_log"
  if [[ ${container_started:-0} == 1 ]]; then
    docker rm -f "${NETOPEER2_CONTAINER_NAME:-netopeer2-netconf-2821-patched}" >/dev/null 2>&1 || true
  fi
}

handle_signal() {
  local signal=$1 code=130 elapsed
  [[ $signal == TERM ]] && code=143
  docker exec -d "${NETOPEER2_CONTAINER_NAME:-netopeer2-netconf-2821-patched}" \
    pkill -INT -x afl-fuzz >/dev/null 2>&1 || true
  for ((elapsed = 0; elapsed < 30; elapsed++)); do
    [[ -f ${active_outdir:-}/wrapper-exit-status.txt ]] && break
    sleep 1
  done
  exit "$code"
}

if [[ ${NETOPEER2_RUN_MODE:-} == container ]]; then
  run_in_container "$@"
else
  container_started=0
  trap cleanup_container EXIT
  trap 'handle_signal INT' INT
  trap 'handle_signal TERM' TERM
  run_on_host "$@"
fi

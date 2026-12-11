#!/bin/sh
set -eu

if [ "$#" -ne 3 ]; then
    echo "usage: run-host-campaign.sh SECONDS SEED LABEL" >&2
    exit 2
fi
seconds=$1
seed=$2
label=$3
repo_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
results_root=${RESULTS_ROOT:-"$repo_dir/results"}
campaign_dir="$results_root/$label"
mkdir -p "$campaign_dir"
image_tag=${IMAGE_TAG:-codex-freediameter-libfuzzer:1.6.0}
image_id=$(docker image inspect "$image_tag" --format '{{.Id}}')
host_uid=$(id -u)
host_gid=$(id -g)
start_utc=$(date -u +'%Y-%m-%dT%H:%M:%S.%NZ')
start_mono_ns=$(python3 -c 'import time; print(time.monotonic_ns())')
docker_version=$(docker version --format '{{.Client.Version}} / {{.Server.Version}}')
printf 'requested_seconds=%s\nseed=%s\nlabel=%s\nimage_tag=%s\nimage_id=%s\ndocker_version=%s\nstart_utc=%s\nstart_monotonic_ns=%s\n' \
    "$seconds" "$seed" "$label" "$image_tag" "$image_id" "$docker_version" "$start_utc" "$start_mono_ns" \
    > "$campaign_dir/host-run-metadata.txt"

set +e
docker run --rm --network=none --security-opt=no-new-privileges \
    --user "$host_uid:$host_gid" \
    --workdir "/results/$label" \
    --mount "type=bind,src=$results_root,dst=/results" \
    --entrypoint /opt/freediameter-benchmark/run-campaign.sh \
    "$image_tag" "$seconds" "$seed" "$label"
exit_code=$?
set -e

end_utc=$(date -u +'%Y-%m-%dT%H:%M:%S.%NZ')
end_mono_ns=$(python3 -c 'import time; print(time.monotonic_ns())')
elapsed_ns=$((end_mono_ns - start_mono_ns))
printf 'end_utc=%s\nend_monotonic_ns=%s\nwrapper_elapsed_seconds=%.3f\ncontainer_exit_code=%s\n' \
    "$end_utc" "$end_mono_ns" "$(python3 -c "print($elapsed_ns / 1000000000)")" "$exit_code" \
    >> "$campaign_dir/host-run-metadata.txt"
exit "$exit_code"

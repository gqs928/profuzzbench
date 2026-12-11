#!/bin/sh
set -eu

if [ "$#" -ne 2 ]; then
    echo "usage: run-host-campaign.sh SECONDS LABEL" >&2
    exit 2
fi
seconds=$1
label=$2
repo_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
results_root=${RESULTS_ROOT:-"$repo_dir/results"}
campaign_dir="$results_root/$label"
mkdir -p "$campaign_dir"
image_tag=${IMAGE_TAG:-codex-go-diameter-libfuzzer:4.6.0}
image_id=$(docker image inspect "$image_tag" --format '{{.Id}}')
host_uid=$(id -u)
host_gid=$(id -g)
docker_version=$(docker version --format '{{.Client.Version}} / {{.Server.Version}}')
printf 'image_tag=%s\nimage_id=%s\ndocker_version=%s\n' \
    "$image_tag" "$image_id" "$docker_version" > "$campaign_dir/docker-metadata.txt"

set +e
docker run --rm --network=none --security-opt=no-new-privileges \
    --memory=2048m --memory-swap=2048m --cpus=1 \
    --user "$host_uid:$host_gid" \
    --workdir "/results/$label" \
    --mount "type=bind,src=$results_root,dst=/results" \
    "$image_tag" "$seconds" "$label"
exit_code=$?
set -e
exit "$exit_code"

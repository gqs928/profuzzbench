#!/bin/bash
set -euo pipefail

mode=${1:-preflight}
case "$mode" in
  preflight) duration=60; run=preflight-60s ;;
  formal) duration=1800; run=formal-30m ;;
  *) echo "usage: $0 {preflight|formal}" >&2; exit 2 ;;
esac

base=/results/$run
rm -rf "$base"
mkdir -p "$base/inputs" "$base/crashes" "$base/corpus-seeds"
cp -a /opt/benchmark/seeds/. "$base/corpus-seeds/"

# Match the upstream scanner's local Pluto test topology.
ip addr add 192.1.2.23/32 dev lo 2>/dev/null || true
echo "mode=$mode requested_seconds=$duration seed=20261115 target=pluto/UDP:500" | tee "$base/run.log"

start_epoch=$(date +%s)
deadline=$((start_epoch + duration))
iteration=0
alive_count=0
ready_count=0
crash_count=0
packet_bytes=0

while [ "$(date +%s)" -lt "$deadline" ]; do
  iteration=$((iteration + 1))
  printf -v input_id '%06d' "$iteration"
  packet="$base/inputs/$input_id.bin"
  metadata="$base/inputs/$input_id.json"
  python3 /opt/benchmark/runner/mutate_ikev2.py \
    /opt/benchmark/seeds/upstream 20261115 "$iteration" "$packet" \
    --metadata-output "$metadata"

  ipsec start >>"$base/run.log" 2>&1
  ready=0
  for _ in $(seq 1 100); do
    if [ -s /run/pluto/pluto.pid ] && ss -H -lun 'sport = :500' | grep -q .; then
      ready=1
      break
    fi
    sleep 0.1
  done
  if [ "$ready" -ne 1 ]; then
    echo "FATAL: Pluto did not become ready on UDP/500 at iteration $iteration" | tee -a "$base/run.log"
    tail -n 100 /tmp/pluto.log >> "$base/run.log" 2>/dev/null || true
    exit 3
  fi
  ready_count=$((ready_count + 1))
  plutopid=$(cat /run/pluto/pluto.pid)
  ipsec add test >>"$base/run.log" 2>&1
  sent=$(python3 /opt/benchmark/runner/send_ikev2_udp.py "$packet" 192.1.2.23)
  packet_bytes=$((packet_bytes + sent))
  sleep 0.1
  if kill -0 "$plutopid" 2>/dev/null; then
    alive_count=$((alive_count + 1))
  else
    crash_count=$((crash_count + 1))
    cp /tmp/pluto.log "$base/crashes/pluto-$input_id.log" 2>/dev/null || true
  fi
  {
    printf '\n--- iteration %s ---\n' "$input_id"
    tail -n 80 /tmp/pluto.log 2>/dev/null || true
  } >>"$base/pluto-tail.log"
  ipsec stop >>"$base/run.log" 2>&1 || true
  if [ $((iteration % 25)) -eq 0 ]; then
    echo "progress iteration=$iteration ready=$ready_count alive=$alive_count crashes=$crash_count packet_bytes=$packet_bytes elapsed=$(( $(date +%s) - start_epoch ))" >>"$base/run.log"
  fi
  sleep 1
done

end_epoch=$(date +%s)
elapsed=$((end_epoch - start_epoch))
printf 'iterations=%s\nready_count=%s\nalive_count=%s\ncrash_count=%s\npacket_bytes=%s\nrequested_seconds=%s\nelapsed_seconds=%s\n' \
  "$iteration" "$ready_count" "$alive_count" "$crash_count" "$packet_bytes" "$duration" "$elapsed" >"$base/metrics.txt"
echo "Done iterations=$iteration ready=$ready_count alive=$alive_count crashes=$crash_count elapsed=${elapsed}s" | tee -a "$base/run.log"
chown -R "${HOST_UID:-1000}:${HOST_GID:-1000}" "$base"

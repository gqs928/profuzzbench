# Libreswan 5.4.1 IKEv2 Pluto benchmark

This profile targets the Libreswan Pluto daemon's IKEv2 UDP parser using the implementation's own `fuzzer-ikev2-01` test as the adaptation reference. It restarts Pluto between datagrams, keeps the IKEv2 header fields and declared packet length consistent, and mutates only the body of three deterministic seeds. Every sent input is saved under the run's `inputs/` directory.

The seeds follow the exact header template in the upstream scanner. Their bodies are intentionally random malformed payload bytes; they are not complete valid IKE negotiations. The seed README records this distinction. Each generated datagram is saved with a JSON sidecar naming its source seed, deterministic campaign seed, body mutations, packet hash, and preserved header fields. The campaign has no coverage feedback, so it reports input count/bytes and process survival only. AFLNet stability, bitmap, and source coverage are not applicable.

The runner supports a 60-second preflight and a 1,800-second formal campaign. It uses the official test connection, an isolated container-local address alias, and UDP port 500. Raw daemon tails, command log, exact inputs, crash logs, run parameters, and timestamps are retained under `results/`.

## Standard run entry

Build the image with `./build.sh` and run `./run.sh OUTDIR DURATION_SECONDS SEED`. For example: `./run.sh ./results/run-30m 1800 20261115`. This preserves the existing deterministic IKE_SA_INIT-over-loopback Pluto profile and requires Docker NET_ADMIN/NET_RAW capabilities for the isolated loopback topology.


## Build with an Ubuntu mirror

`build.sh` defaults to the Ubuntu archive. If it is slow or unavailable, set `UBUNTU_MIRROR` to an official Ubuntu mirror; `DOCKER_BUILD_NETWORK` defaults to `host`. For example:

```sh
UBUNTU_MIRROR=http://ftp.jaist.ac.jp/pub/Linux/ubuntu ./build.sh
```

APT signature verification remains enabled. Record the selected mirror and exact package inventory with build evidence.

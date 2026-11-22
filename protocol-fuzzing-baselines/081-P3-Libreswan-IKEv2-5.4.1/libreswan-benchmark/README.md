# Libreswan 5.4.1 IKEv2 Pluto benchmark

This profile targets the Libreswan Pluto daemon's IKEv2 UDP parser using the implementation's own `fuzzer-ikev2-01` test as the adaptation reference. It restarts Pluto between datagrams, keeps the IKEv2 header fields and declared packet length consistent, and mutates only the body of three deterministic seeds. Every sent input is saved under the run's `inputs/` directory.

The seeds follow the exact header template in the upstream scanner. Their bodies are intentionally random malformed payload bytes; they are not complete valid IKE negotiations. The seed README records this distinction. Each generated datagram is saved with a JSON sidecar naming its source seed, deterministic campaign seed, body mutations, packet hash, and preserved header fields. The campaign has no coverage feedback, so it reports input count/bytes and process survival only. AFLNet stability, bitmap, and source coverage are not applicable.

The runner supports a 60-second preflight and a 1,800-second formal campaign. It uses the official test connection, an isolated container-local address alias, and UDP port 500. Raw daemon tails, command log, exact inputs, crash logs, run parameters, and timestamps are retained under `results/`.

# Seed provenance

The three seed packets are deterministic, scanner-template-derived IKEv2 SA_INIT inputs. Their 28-byte headers follow Libreswan 5.4.1's official `testing/pluto/fuzzer-ikev2-01/ikev2-fuzzing-scanner.sh`: initiator SPI `cf03939d5a085245`, zero responder SPI, Next Payload `0x21` (SA), IKEv2 version `0x20`, exchange `0x22` (IKE_SA_INIT), initiator flag `0x08`, message ID zero, and an updated big-endian IKE packet length. The bodies are fixed deterministic byte patterns generated for these seeds; they are intentionally malformed/random SA payload data, following the upstream scanner's stated strategy of retaining header fields and randomizing the rest. These are parser probes, not complete interoperable IKE handshakes. SHA-256 digests are in `upstream/SHA256SUMS.txt`.

The formal runner is expected to mutate these input files while preserving the packet-length field. No generated input should be described as a standards-valid SA payload unless a decoder check proves it.

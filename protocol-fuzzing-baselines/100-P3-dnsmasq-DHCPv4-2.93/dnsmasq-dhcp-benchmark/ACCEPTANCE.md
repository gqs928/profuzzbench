# #100 dnsmasq DHCPv4 2.93 acceptance

## Scope and version

The upstream download index marks dnsmasq 2.93 as the latest stable release, verified on 2026-11-18 ([official index](https://thekelleys.org.uk/dnsmasq/)). This is a dedicated DHCPv4 profile for dnsmasq, separate from #93, which fuzzed dnsmasq's TFTP server. The target here is a local DHCPv4 server on UDP/67 with AFLNet sending BOOTP datagrams from source port 68. It does not model DHCP relay behavior or claim a full lease-state-machine campaign.

Seeds are deterministic BOOTREQUEST packets based on RFC 2131 BOOTP fixed fields and DHCP option framing. Ten cases cover DISCOVER, selecting REQUEST, INFORM with `ciaddr`, RELEASE, DECLINE, vendor/host options, overloaded `file`, truncated TLV, missing magic cookie, and undersized BOOTP input. These are generated parser inputs, not packet captures. Their bytes and SHA-256 manifest are included.

## Runtime requirements and preflight

The container uses Docker `--network none`, one CPU, and a 4 GiB memory limit. dnsmasq exits unless the container has `NET_ADMIN`, even when it runs as root and listens only on loopback. The profile grants that capability inside the isolated container network namespace and documents the limitation; it does not enable external networking. An initial short smoke without the capability failed for this reason and is retained as excluded diagnostic evidence under `results-user/dnsmasq-100-preflight/`. The corrected 60-second preflight completed 61.028 seconds, 451 executions and 39 queue paths, with zero crash/hang; all 39 paths were accounted for during replay, including one oversized UDP datagram rejected before send. Its DHCPINFORM smoke received a DHCPACK and the server survived.

## Formal run

- Image: `dnsmasq-dhcp-benchmark:2.93`; formal container and image IDs are in `image-cleanup.txt`.
- Isolation: Docker network `none`, `NET_ADMIN` capability in the isolated namespace, one CPU, 4 GiB memory.
- Measured campaign interval: 1,801.015 seconds; fuzzer exit 0; duration wrapper exit 124 after the configured timer; Docker exit 0.
- AFLNet feedback: 13,603 executions, 154 paths (144 found during the run), 12 cycles, 84.48% stability, 3.49% bitmap feedback, 0 unique crashes, 0 unique hangs. Bitmap is AFLNet feedback, not source-line coverage.
- Post-run replay: 154/154 inputs accounted for; 152 datagrams sent, 2 inputs above the IPv4 UDP payload limit rejected before send, 0 transport errors, 22 responses, 130 reply timeouts, and the dnsmasq server survived.
- Seed integrity: all 10 seed hashes passed before and after the campaign. Post-smoke sent valid DHCPINFORM and received a 300-byte DHCPACK BOOTREPLY while the server remained alive.

A reply timeout means the testcase produced no datagram reply within the replay window; it is not itself a server crash. The complete per-sample distinctions are preserved in `results-user/dnsmasq-100-formal/replay/queue-replay.json`.

The package includes the adapter patches, source archives, build/package locks, target and AFLNet binaries, seeds, preflight diagnostics, formal corpus, replay results, and cleanup evidence. Automation-framework experience remains in the central experience library only.

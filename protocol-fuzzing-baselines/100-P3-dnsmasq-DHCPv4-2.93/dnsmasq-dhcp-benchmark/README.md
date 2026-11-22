# #100 dnsmasq DHCPv4 baseline

Target: dnsmasq 2.93, the stable upstream release verified against the official download index. The target is the local DHCPv4 server on UDP/67. AFLNet uses UDP datagrams, a client source port of 68, and the `-P DHCP` adapter. The adapter composes the existing TFTP UDP request-boundary helper with a DHCP state extractor that reads the BOOTP operation and option 53. It does not claim to model the full DHCP client/server lease state machine or relay-agent path.

The ten seeds are deterministic BOOTREQUEST datagrams based on RFC 2131 fixed fields and option framing, including common message types, option overload, malformed TLV, missing cookie, and short BOOTP input. They are generated parser inputs, not packet captures. `smoke.py` starts a loopback-only dnsmasq instance and verifies a valid DHCPINFORM receives a DHCPACK. Queue replay accounts for every UDP input and separately reports responses, timeouts, transport errors, IPv4 datagram-limit rejections, and server survival.

The Docker build includes dnsmasq 2.93, AFLNet at commit `0f51f9edf837c2f3d8f0ea98dc3b6c19b4562732`, two sequential AFLNet patches, a parser-state unit check, source/patch SHA-256 manifests, and a build package inventory. The image is intended to run with no external network; all protocol traffic is loopback-only.

```sh
docker build -t dnsmasq-dhcp-benchmark:2.93 .
docker run --rm --network none --cap-add=NET_ADMIN --cpus=1 --memory=4g --memory-swap=4g \
  -v "$PWD/results:/work/results" dnsmasq-dhcp-benchmark:2.93 \
  -c '/work/run.sh /work/results/dnsmasq-dhcp-30m 1800s'
```

Use a separate output directory and a short duration for preflight. The per-protocol ZIP contains implementation, seeds, adapter, and result evidence; automation-framework experience stays in the central experience library.

The container needs `NET_ADMIN` because dnsmasq checks this capability when configuring DHCP. The container still uses `--network none`; the capability applies only inside its isolated network namespace and does not enable external networking.

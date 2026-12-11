# Direct Kerby KDC UDP driver

`harness/KerbyKdcUdpFuzzer.java` starts Kerby 2.1.2 `KdcServer` on a loopback UDP port and sends each Jazzer input to that listener. It records submitted datagrams and nonempty KDC replies separately. The UDP payload cap is 65,507 bytes. Empty and over-limit inputs are skipped because they cannot be sent as a valid UDP datagram.

Build and run a 60-second direct-path preflight:

```sh
./build.sh
./run.sh ./results/direct-udp-preflight-60s 60 1
```

The formal direct-path run is only justified after the preflight exits 0, reports nonzero datagrams, and reports KDC replies for valid request fixtures:

```sh
./run.sh ./results/direct-udp-formal-30m 1800 1
```

The historical `KerbyMessageFuzzer` parser-only formal results are retained under `results/formal-30m/`; they do not establish listener-path acceptance. Known parser findings documented in `ACCEPTANCE.md` remain findings and must not be reported as clean results.

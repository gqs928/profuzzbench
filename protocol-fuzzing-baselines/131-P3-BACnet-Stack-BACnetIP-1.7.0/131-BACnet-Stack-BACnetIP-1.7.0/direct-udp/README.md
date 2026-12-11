# BACnet/IP direct UDP harness

This entry retains the upstream NPDU/APDU router fuzz seam and adds real loopback UDP ingress. Each fuzz input is placed in a BVLC Original-Unicast-NPDU datagram, sent with `sendto()` to the production Linux BACnet/IP port bound on `lo`, read by upstream `bip_receive()` (including BVLC handling), then passed to `my_routing_npdu_handler(BIP_Net, ...)`. The test harness counts sent/received datagrams, BVLC decodes, handler calls, service responses, and socket errors.

Build with `./direct-udp/build.sh`; use the package root `./run.sh OUTDIR DURATION_SECONDS SEED` (thin delegate to `./direct-udp/run.sh`); replay every persisted input through the same UDP/BVLC/router path with `./direct-udp/replay-corpus.sh CORPUS_DIR`. The direct path is local UDP/BACnet/IP ingress into the upstream router and handlers. It does not claim full external device interoperability or reset all application state between inputs.

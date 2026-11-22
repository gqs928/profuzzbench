# Apache Kerby 2.1.2: zero-byte message finding

The exact reproducer is `corpus/empty.bin` (0 bytes; SHA-256 `e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855`). The unfiltered harness calls `KrbCodec.decodeMessage(ByteBuffer.wrap(data))` and reaches an uncaught `NullPointerException` at `KrbCodec.java:93`: `Asn1.parse` returns null when the buffer has no bytes, then `parsingResult.tag()` is dereferenced.

This input is reachable through the UDP path in the released source: `KdcNetwork.checkUdpMessage` queues received datagrams (including zero-length datagrams), `DefaultInternalKdcServerImpl` dispatches the transport to `DefaultKdcHandler`, and `KdcHandler.handleMessage` calls `KrbCodec.decodeMessage` while catching `IOException` only. The outer handler catches `Exception` and releases the transport.

For the separate 30-minute exploration, the benchmark harness filters only zero-byte inputs so the already captured finding does not terminate the run repeatedly. All non-empty inputs still reach the same decoder. This boundary is called out in the acceptance report and central framework experience library.

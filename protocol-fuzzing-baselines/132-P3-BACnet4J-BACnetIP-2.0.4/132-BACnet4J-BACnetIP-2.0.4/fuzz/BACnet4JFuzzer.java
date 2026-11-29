package com.serotonin.bacnet4j.npdu.ip;

import com.serotonin.bacnet4j.type.constructed.ServicesSupported;
import com.serotonin.bacnet4j.type.primitive.OctetString;
import org.free.bacnet4j.util.ByteQueue;

public final class BACnet4JFuzzer {
    private BACnet4JFuzzer() {
    }

    private static final class Parser extends IpNetwork.IncomingMessageExecutor {
        Parser(byte[] input) {
            super(new IpNetwork(), new ByteQueue(input), new OctetString(new byte[6]));
            servicesSupported = new ServicesSupported();
            servicesSupported.setAll(true);
        }

        void decode() throws Exception {
            parseFrame();
            parseApdu();
        }
    }

    public static void fuzzerTestOneInput(byte[] input) {
        try {
            new Parser(input).decode();
        } catch (IndexOutOfBoundsException truncatedPacket) {
            // The production IncomingRequestParser.run() boundary contains this rejection.
        } catch (RuntimeException unexpected) {
            throw unexpected;
        } catch (Exception ignored) {
            // Malformed packets are rejected by the parser through exceptions.
        }
    }
}

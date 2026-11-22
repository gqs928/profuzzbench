package org.openmuc.j60870;

import java.io.ByteArrayInputStream;
import java.io.IOException;
import java.net.Socket;

import org.openmuc.j60870.internal.ExtendedDataInputStream;

/** Jazzer entry point for the upstream IEC 60870-5-104 APCI and ASDU decoders. */
public final class J60870Fuzzer {
    private static final int MAX_FRAMES_PER_INPUT = 8;

    private J60870Fuzzer() {}

    public static void fuzzerTestOneInput(byte[] input) {
        ConnectionSettings settings = new ConnectionSettings();
        try (Socket socket = new Socket();
                ExtendedDataInputStream stream = new ExtendedDataInputStream(new ByteArrayInputStream(input))) {
            for (int frame = 0; frame < MAX_FRAMES_PER_INPUT && stream.available() > 0; frame++) {
                int availableBefore = stream.available();
                APdu apdu = APdu.decode(socket, settings, stream);
                if (apdu.getApciType() == APdu.ApciType.I_FORMAT) {
                    byte[] asdu = apdu.getASduBuffer();
                    try (ExtendedDataInputStream asduStream = new ExtendedDataInputStream(
                            new ByteArrayInputStream(asdu))) {
                        ASdu.decode(asduStream, settings, asdu.length);
                    }
                }
                if (stream.available() >= availableBefore) {
                    break;
                }
            }
        }
        catch (IOException expectedMalformedFrameOrAsdu) {
            // Rejection is a normal parser outcome; unexpected runtime errors remain findings.
        }
    }
}

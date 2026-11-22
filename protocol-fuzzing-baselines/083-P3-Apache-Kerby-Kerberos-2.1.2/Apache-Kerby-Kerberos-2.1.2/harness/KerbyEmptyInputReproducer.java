package baseline;

import java.io.IOException;
import java.nio.ByteBuffer;
import org.apache.kerby.kerberos.kerb.KrbCodec;

/** Unfiltered target retained to reproduce the zero-byte input finding. */
public final class KerbyEmptyInputReproducer {
    private KerbyEmptyInputReproducer() {}

    public static void fuzzerTestOneInput(byte[] data) {
        try {
            KrbCodec.decodeMessage(ByteBuffer.wrap(data));
        } catch (IOException expectedForMalformedInput) {
            // The observed zero-byte failure is an uncaught NullPointerException.
        }
    }
}

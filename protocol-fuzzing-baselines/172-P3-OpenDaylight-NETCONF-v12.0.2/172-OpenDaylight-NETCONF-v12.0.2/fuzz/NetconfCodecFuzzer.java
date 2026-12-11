import io.netty.buffer.Unpooled;
import io.netty.channel.embedded.EmbeddedChannel;
import org.opendaylight.netconf.codec.ChunkedFrameDecoder;
import org.opendaylight.netconf.codec.EOMFrameDecoder;
import org.opendaylight.netconf.codec.XMLMessageDecoder;

/** Isolated, fragmented-input driver for OpenDaylight NETCONF framing and XML decoding. */
public final class NetconfCodecFuzzer {
    private NetconfCodecFuzzer() { }

    public static void fuzzerTestOneInput(final byte[] data) {
        decode(data, false);
        decode(data, true);
    }

    private static void decode(final byte[] data, final boolean chunked) {
        final var framing = chunked ? new ChunkedFrameDecoder(16 * 1024 * 1024) : new EOMFrameDecoder();
        final var channel = new EmbeddedChannel(framing, new XMLMessageDecoder());
        try {
            for (int offset = 0; offset < data.length; offset += 17) {
                final int length = Math.min(17, data.length - offset);
                channel.writeInbound(Unpooled.wrappedBuffer(data, offset, length));
                Object message;
                while ((message = channel.readInbound()) != null) {
                    if (message instanceof io.netty.util.ReferenceCounted counted) { counted.release(); }
                }
            }
            channel.flush();
        } catch (Exception expectedMalformedInput) {
            // Malformed framing/XML is an expected reject path; unexpected Errors remain visible to Jazzer.
        } finally {
            try { channel.finishAndReleaseAll(); } catch (Exception expectedMalformedInput) { }
        }
    }
}

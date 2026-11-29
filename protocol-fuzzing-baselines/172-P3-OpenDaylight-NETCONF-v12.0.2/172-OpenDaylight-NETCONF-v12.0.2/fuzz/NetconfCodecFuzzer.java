import io.netty.buffer.Unpooled;
import io.netty.channel.embedded.EmbeddedChannel;
import io.netty.handler.codec.DecoderException;
import org.opendaylight.netconf.api.messages.NetconfMessage;
import org.opendaylight.netconf.codec.ChunkedFrameDecoder;
import org.opendaylight.netconf.codec.EOMFrameDecoder;
import org.opendaylight.netconf.codec.XMLMessageDecoder;

public final class NetconfCodecFuzzer {
    private static final int MAX_INPUT = 65536;
    private static final int FRAGMENT_SIZE = 17;
    private static final int MAX_CHUNK_SIZE = 65536;

    public static void fuzzerTestOneInput(byte[] data) {
        runInput(data);
    }

    static int runInput(byte[] data) {
        if (data.length < 2 || data.length > MAX_INPUT) {
            return 0;
        }

        final var frameDecoder = data[0] == '1'
            ? new ChunkedFrameDecoder(MAX_CHUNK_SIZE) : new EOMFrameDecoder();
        final var channel = new EmbeddedChannel(frameDecoder, new XMLMessageDecoder());
        var accepted = 0;
        try {
            for (var offset = 1; offset < data.length; offset += FRAGMENT_SIZE) {
                final var length = Math.min(FRAGMENT_SIZE, data.length - offset);
                channel.writeInbound(Unpooled.wrappedBuffer(data, offset, length));
                accepted += drainMessages(channel);
            }
            accepted += drainMessages(channel);
        } catch (DecoderException | IllegalStateException expectedMalformedInput) {
            // Invalid frame syntax is a normal parser rejection.
        } finally {
            try {
                channel.finishAndReleaseAll();
            } catch (DecoderException | IllegalStateException expectedIncompleteFrame) {
                // Incomplete framing at end of input is also a normal rejection.
            }
        }
        return accepted;
    }

    private static int drainMessages(EmbeddedChannel channel) {
        var accepted = 0;
        Object message;
        while ((message = channel.readInbound()) != null) {
            if (message instanceof NetconfMessage) {
                accepted++;
            }
        }
        return accepted;
    }

    public static void main(String[] args) throws Exception {
        for (var path : args) {
            final var count = runInput(java.nio.file.Files.readAllBytes(java.nio.file.Path.of(path)));
            if (count != 1) {
                throw new IllegalStateException(path + " dispatched " + count + " NETCONF messages");
            }
            System.out.println(path + ": one NETCONF message decoded");
        }
    }
}

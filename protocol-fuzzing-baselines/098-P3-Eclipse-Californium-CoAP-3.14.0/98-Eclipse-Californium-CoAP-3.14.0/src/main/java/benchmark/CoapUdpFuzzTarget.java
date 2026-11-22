package benchmark;

import org.eclipse.californium.core.coap.MessageFormatException;
import org.eclipse.californium.core.network.serialization.UdpDataParser;
import java.util.concurrent.atomic.AtomicLong;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

/** Jazzer entry point for Californium's upstream CoAP UDP message parser. */
public final class CoapUdpFuzzTarget {
    private static final UdpDataParser PARSER = new UdpDataParser();
    private static final Pattern EMPTY_MESSAGE_PAYLOAD =
            Pattern.compile("Empty message contains ([0-9]+) bytes payload!");
    private static final Pattern BLOCK_OPTION_PAYLOAD_OVERSIZE = Pattern.compile(
            "Message with ([0-9]+) bytes payload exceeds the blocksize of ([0-9]+) bytes!");
    private static final AtomicLong KNOWN_EMPTY_MESSAGE_REJECTIONS = new AtomicLong();
    private static final AtomicLong KNOWN_BLOCK_PAYLOAD_REJECTIONS = new AtomicLong();

    static {
        Runtime.getRuntime().addShutdownHook(new Thread(() -> {
            System.err.println("KNOWN_EMPTY_MESSAGE_REJECTIONS="
                    + KNOWN_EMPTY_MESSAGE_REJECTIONS.get());
            System.err.println("KNOWN_BLOCK_PAYLOAD_REJECTIONS="
                    + KNOWN_BLOCK_PAYLOAD_REJECTIONS.get());
        }));
    }

    private CoapUdpFuzzTarget() {}

    public static void fuzzerTestOneInput(byte[] data) {
        try {
            PARSER.parseMessage(data);
        } catch (MessageFormatException expectedForMalformedMessages) {
            // Invalid CoAP messages are represented by this documented parser exception.
        } catch (IllegalStateException knownEmptyMessagePayload) {
            if (isKnownEmptyMessagePayload(data, knownEmptyMessagePayload)) {
                KNOWN_EMPTY_MESSAGE_REJECTIONS.incrementAndGet();
                return;
            }
            if (isKnownBlockPayloadRejection(data, knownEmptyMessagePayload)) {
                KNOWN_BLOCK_PAYLOAD_REJECTIONS.incrementAndGet();
                return;
            }
            throw knownEmptyMessagePayload;
        }
    }

    private static boolean isKnownEmptyMessagePayload(byte[] data, IllegalStateException exception) {
        Matcher match = EMPTY_MESSAGE_PAYLOAD.matcher(String.valueOf(exception.getMessage()));
        return match.matches() && payloadMarkerMatches(data, 0, match.group(1));
    }

    private static boolean isKnownBlockPayloadRejection(byte[] data, IllegalStateException exception) {
        Matcher match = BLOCK_OPTION_PAYLOAD_OVERSIZE.matcher(String.valueOf(exception.getMessage()));
        if (!match.matches() || data.length < 5 || (data[0] & 0xc0) != 0x40) return false;
        int code = data[1] & 0xff;
        if (!((code >= 1 && code <= 31) || (code >= 64 && code <= 191))) return false;
        try {
            if (Integer.parseInt(match.group(1)) <= Integer.parseInt(match.group(2))) return false;
        } catch (NumberFormatException tooLarge) {
            return false;
        }
        return payloadMarkerMatches(data, code, match.group(1));
    }

    private static boolean payloadMarkerMatches(byte[] data, int code, String payloadLength) {
        if (data.length < 5 || (data[0] & 0xc0) != 0x40 || (data[1] & 0xff) != code) return false;
        final int reportedPayloadLength;
        try {
            reportedPayloadLength = Integer.parseInt(payloadLength);
        } catch (NumberFormatException tooLarge) {
            return false;
        }
        int tokenLength = data[0] & 0x0f;
        int payloadMarker = data.length - reportedPayloadLength - 1;
        return payloadMarker >= 4 + tokenLength
                && payloadMarker < data.length
                && (data[payloadMarker] & 0xff) == 0xff;
    }

    static long knownEmptyMessageRejectionCount() {
        return KNOWN_EMPTY_MESSAGE_REJECTIONS.get();
    }

    static long knownBlockPayloadRejectionCount() {
        return KNOWN_BLOCK_PAYLOAD_REJECTIONS.get();
    }
}

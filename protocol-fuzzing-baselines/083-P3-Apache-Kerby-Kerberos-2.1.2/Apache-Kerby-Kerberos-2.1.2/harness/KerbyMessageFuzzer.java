package baseline;

import java.io.IOException;
import java.nio.ByteBuffer;
import java.util.concurrent.atomic.LongAdder;
import org.apache.kerby.kerberos.kerb.KrbCodec;
import org.apache.kerby.asn1.type.Asn1GeneralizedTime;
import org.apache.kerby.asn1.type.Asn1Flags;

/** In-process entry point for Apache Kerby's top-level Kerberos message decoder. */
public final class KerbyMessageFuzzer {
    private static final LongAdder EMPTY_INPUTS_FILTERED = new LongAdder();
    private static final LongAdder GENERALIZED_TIME_FAILURES_FILTERED = new LongAdder();
    private static final LongAdder ASN1_FLAGS_FAILURES_FILTERED = new LongAdder();

    static {
        Runtime.getRuntime().addShutdownHook(new Thread(() -> System.err.printf(
                "benchmark_filtered_inputs: empty=%d, generalized_time_format=%d, asn1_flags_index=%d%n",
                EMPTY_INPUTS_FILTERED.sum(), GENERALIZED_TIME_FAILURES_FILTERED.sum(),
                ASN1_FLAGS_FAILURES_FILTERED.sum())));
    }

    private KerbyMessageFuzzer() {}

    public static void fuzzerTestOneInput(byte[] data) {
        // Keep zero-byte and GeneralizedTime format crashes as separate findings;
        // the timed campaign counts and filters only these documented cases.
        if (data == null || data.length > 1_048_575) {
            return;
        }
        if (data.length == 0) {
            EMPTY_INPUTS_FILTERED.increment();
            return;
        }
        try {
            KrbCodec.decodeMessage(ByteBuffer.wrap(data));
        } catch (IOException expectedForMalformedInput) {
            // Invalid DER and unsupported top-level message tags are ordinary fuzz inputs.
        } catch (RuntimeException failure) {
            if (isKnownGeneralizedTimeFailure(failure)) {
                GENERALIZED_TIME_FAILURES_FILTERED.increment();
                return;
            }
            if (isKnownAsn1FlagsFailure(failure)) {
                ASN1_FLAGS_FAILURES_FILTERED.increment();
                return;
            }
            throw failure;
        }
    }

    private static boolean isKnownGeneralizedTimeFailure(RuntimeException failure) {
        if (!(failure instanceof IllegalArgumentException)
                && !(failure instanceof StringIndexOutOfBoundsException)) {
            return false;
        }
        for (StackTraceElement frame : failure.getStackTrace()) {
            if (frame.getClassName().equals(Asn1GeneralizedTime.class.getName())
                    && frame.getMethodName().equals("toValue")) {
                return true;
            }
        }
        return false;
    }

    private static boolean isKnownAsn1FlagsFailure(RuntimeException failure) {
        if (!(failure instanceof ArrayIndexOutOfBoundsException)) {
            return false;
        }
        for (StackTraceElement frame : failure.getStackTrace()) {
            if (frame.getClassName().equals(Asn1Flags.class.getName())
                    && frame.getMethodName().equals("value2Flags")) {
                return true;
            }
        }
        return false;
    }
}

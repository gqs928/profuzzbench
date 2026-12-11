package baseline;

import java.io.File;
import java.io.IOException;
import java.net.DatagramPacket;
import java.net.DatagramSocket;
import java.net.InetAddress;
import java.net.SocketException;
import java.nio.file.Files;
import java.util.concurrent.atomic.LongAdder;
import org.apache.kerby.kerberos.kerb.KrbException;
import org.apache.kerby.kerberos.kerb.server.KdcServer;
import org.apache.kerby.util.NetworkUtil;

/** Drives Kerby through its real loopback KDC UDP listener. */
public final class KerbyKdcUdpFuzzer {
    private static final int PORT = NetworkUtil.getServerPort();
    private static final LongAdder DATAGRAMS = new LongAdder();
    private static final LongAdder REPLIES = new LongAdder();
    private static final DatagramSocket CLIENT = openClient();
    private static final byte[] RESPONSE_BUFFER = new byte[65507];
    private static final DatagramPacket RESPONSE = new DatagramPacket(
            RESPONSE_BUFFER, RESPONSE_BUFFER.length);
    private static final KdcServer KDC = startKdc();

    static {
        Runtime.getRuntime().addShutdownHook(new Thread(() -> {
            System.err.printf("kerby_udp_drive: datagrams=%d replies=%d%n",
                    DATAGRAMS.sum(), REPLIES.sum());
            CLIENT.close();
            try { KDC.stop(); } catch (KrbException e) {
                System.err.println("KDC shutdown error: " + e);
            }
        }));
    }

    private KerbyKdcUdpFuzzer() { }

    private static DatagramSocket openClient() {
        try {
            DatagramSocket socket = new DatagramSocket();
            // Back-pressure keeps a fast fuzzer from queueing UDP requests faster
            // than the production KDC can decode and respond to them.
            socket.setSoTimeout(5);
            return socket;
        } catch (SocketException e) {
            throw new ExceptionInInitializerError(e);
        }
    }

    private static KdcServer startKdc() {
        try {
            File work = Files.createTempDirectory("kerby-kdc-fuzz-").toFile();
            KdcServer server = new KdcServer();
            server.setKdcRealm("FUZZ.TEST");
            server.setKdcHost("127.0.0.1");
            server.setKdcUdpPort(PORT);
            server.setAllowUdp(true);
            server.setAllowTcp(false);
            server.setWorkDir(work);
            server.init();
            server.start();
            return server;
        } catch (Exception e) {
            throw new ExceptionInInitializerError(e);
        }
    }

    public static void fuzzerTestOneInput(byte[] data) {
        if (data == null || data.length == 0 || data.length > 65507) return;
        try {
            CLIENT.send(new DatagramPacket(data, data.length,
                    InetAddress.getLoopbackAddress(), PORT));
            DATAGRAMS.increment();
            try {
                RESPONSE.setLength(RESPONSE_BUFFER.length);
                CLIENT.receive(RESPONSE);
                if (RESPONSE.getLength() > 0) REPLIES.increment();
            } catch (java.net.SocketTimeoutException ignored) {
                // Invalid KDC datagrams may be silently discarded.
            }
        } catch (IOException e) {
            throw new IllegalStateException("loopback Kerby KDC exchange failed", e);
        }
    }
}

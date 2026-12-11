package org.openmuc.j60870;

import java.io.IOException;
import java.net.InetAddress;
import java.net.ServerSocket;
import java.net.Socket;
import java.net.SocketTimeoutException;
import java.util.concurrent.atomic.AtomicLong;

import com.code_intelligence.jazzer.api.BugDetectors;
import com.code_intelligence.jazzer.api.SilentCloseable;

/** Drives the upstream IEC 60870-5-104 server over loopback TCP. */
public final class NetworkJ60870Fuzzer {
    private static final AtomicLong CONNECTIONS = new AtomicLong();
    private static final AtomicLong ASDUS = new AtomicLong();
    private static volatile Server target;
    private static volatile int port;
    private static volatile SilentCloseable networkPermission;

    private NetworkJ60870Fuzzer() {}

    public static void fuzzerInitialize(String[] args) throws Exception {
        // The only network destination in this harness is its own ephemeral loopback listener.
        networkPermission = BugDetectors.allowNetworkConnections(
                (host, requestedPort) -> requestedPort == port
                        && (host.equals("localhost") || host.equals("127.0.0.1") || host.equals("::1")));
        try (ServerSocket reservation = new ServerSocket(0, 1, InetAddress.getLoopbackAddress())) {
            port = reservation.getLocalPort();
        }
        target = Server.builder().setBindAddr(InetAddress.getLoopbackAddress()).setPort(port).build();
        target.start(new ServerEventListener() {
            @Override
            public ConnectionEventListener connectionIndication(Connection connection) {
                CONNECTIONS.incrementAndGet();
                return new ConnectionEventListener() {
                    @Override
                    public void newASdu(Connection connection, ASdu aSdu) {
                        ASDUS.incrementAndGet();
                    }

                    @Override
                    public void connectionClosed(Connection connection, IOException e) {}

                    @Override
                    public void dataTransferStateChanged(Connection connection, boolean stopped) {}
                };
            }

            @Override
            public void serverStoppedListeningIndication(IOException e) {}

            @Override
            public void connectionAttemptFailed(IOException e) {}
        });
        Thread.sleep(100);
    }

    public static void fuzzerTestOneInput(byte[] input) {
        if (input == null || input.length == 0 || input.length > 65536) return;
        try (Socket socket = new Socket(InetAddress.getLoopbackAddress(), port)) {
            socket.setSoTimeout(100);
            socket.getOutputStream().write(new byte[] { 0x68, 0x04, 0x07, 0x00, 0x00, 0x00 });
            socket.getOutputStream().flush();
            byte[] startConfirmation = new byte[6];
            int confirmationBytes = socket.getInputStream().read(startConfirmation);
            if (confirmationBytes != 6 || startConfirmation[0] != 0x68 || startConfirmation[2] != 0x0b) return;
            socket.getOutputStream().write(input);
            socket.getOutputStream().flush();
            byte[] response = new byte[256];
            try {
                socket.getInputStream().read(response);
            } catch (SocketTimeoutException expectedSilence) {
                // Some legal and malformed APCI frames don't require a response.
            }
        } catch (IOException expectedMalformedFrameOrPeerClose) {
            // Protocol rejection and connection teardown are normal fuzz outcomes.
        }
    }

    public static void fuzzerTearDown() {
        if (target != null) target.stop();
        if (networkPermission != null) networkPermission.close();
        System.err.printf("DIRECT_PROTOCOL_STATS connections=%d asdus=%d%n", CONNECTIONS.get(), ASDUS.get());
    }
}

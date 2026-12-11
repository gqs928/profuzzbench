package com.serotonin.bacnet4j.npdu.ip;

import java.net.DatagramPacket;
import java.net.DatagramSocket;
import java.net.InetAddress;
import java.net.InetSocketAddress;
import java.net.SocketException;
import java.net.SocketTimeoutException;
import java.util.Arrays;
import java.util.concurrent.TimeUnit;
import java.util.concurrent.atomic.AtomicLong;

import com.serotonin.bacnet4j.LocalDevice;
import com.serotonin.bacnet4j.transport.Transport;

/** Sends complete fuzz datagrams through the production BACnet/IP UDP listener. */
public final class BACnet4JFuzzer {
    private static final int MAX_DATAGRAM = 2048;
    private static final AtomicLong INPUTS = new AtomicLong();
    private static final AtomicLong UDP_SENT = new AtomicLong();
    private static final AtomicLong RESPONSES = new AtomicLong();
    private static final AtomicLong SOCKET_ERRORS = new AtomicLong();
    private static final AtomicLong TIMEOUTS = new AtomicLong();
    private static final DatagramSocket CLIENT;
    private static final IpNetwork NETWORK;
    private static final LocalDevice DEVICE;
    private static final int SERVER_PORT;

    static {
        try {
            DatagramSocket reservation = new DatagramSocket(0, InetAddress.getByName("127.0.0.1"));
            SERVER_PORT = reservation.getLocalPort();
            reservation.close();
            NETWORK = new IpNetwork("127.0.0.255", SERVER_PORT, "127.0.0.1");
            Transport transport = new Transport(NETWORK);
            DEVICE = new LocalDevice(1234, transport);
            DEVICE.initialize();
            CLIENT = new DatagramSocket(new InetSocketAddress("127.0.0.1", 0));
            CLIENT.setSoTimeout(2);
            Runtime.getRuntime().addShutdownHook(new Thread(() -> {
                CLIENT.close();
                DEVICE.terminate();
            }));
        } catch (Exception e) {
            throw new ExceptionInInitializerError(e);
        }
    }

    private BACnet4JFuzzer() {}

    public static void fuzzerTestOneInput(byte[] raw) {
        INPUTS.incrementAndGet();
        byte[] packet = raw.length > MAX_DATAGRAM ? Arrays.copyOf(raw, MAX_DATAGRAM) : raw;
        long receivedBefore = BACnet4JDirectMetrics.udpReceived.get();
        long completedBefore = BACnet4JDirectMetrics.parserCompleted.get();
        try {
            CLIENT.send(new DatagramPacket(packet, packet.length,
                    InetAddress.getByName("127.0.0.1"), SERVER_PORT));
            UDP_SENT.incrementAndGet();
        } catch (Exception e) {
            SOCKET_ERRORS.incrementAndGet();
            return;
        }
        long deadline = System.nanoTime() + TimeUnit.SECONDS.toNanos(1);
        while (BACnet4JDirectMetrics.parserCompleted.get() <= completedBefore &&
                System.nanoTime() < deadline) {
            Thread.yield();
        }
        if (BACnet4JDirectMetrics.udpReceived.get() <= receivedBefore ||
                BACnet4JDirectMetrics.parserCompleted.get() <= completedBefore) {
            TIMEOUTS.incrementAndGet();
        }
        byte[] response = new byte[MAX_DATAGRAM];
        long responseDeadline = System.nanoTime() + TimeUnit.MILLISECONDS.toNanos(10);
        while (System.nanoTime() < responseDeadline) {
            try {
                CLIENT.receive(new DatagramPacket(response, response.length));
                RESPONSES.incrementAndGet();
            } catch (SocketTimeoutException expected) {
                break;
            } catch (SocketException closed) {
                if (!CLIENT.isClosed()) SOCKET_ERRORS.incrementAndGet();
                break;
            } catch (Exception e) {
                SOCKET_ERRORS.incrementAndGet();
                break;
            }
        }
    }

    public static void printFinalStats() {
        System.err.printf("BACNET4J_DIRECT_FINAL inputs=%d udp_sent=%d udp_received=%d " +
                "parser_started=%d parser_completed=%d apdu_parsed=%d apdu_dispatched=%d " +
                "who_is_handled=%d outbound_apdus_sent=%d responses=%d " +
                "timeouts=%d socket_errors=%d%n",
                INPUTS.get(), UDP_SENT.get(), BACnet4JDirectMetrics.udpReceived.get(),
                BACnet4JDirectMetrics.parserStarted.get(), BACnet4JDirectMetrics.parserCompleted.get(),
                BACnet4JDirectMetrics.apdusParsed.get(), BACnet4JDirectMetrics.apdusDispatched.get(),
                BACnet4JDirectMetrics.whoIsHandled.get(), BACnet4JDirectMetrics.outboundApdusSent.get(),
                RESPONSES.get(), TIMEOUTS.get(), SOCKET_ERRORS.get());
        System.err.flush();
    }

    static {
        Runtime.getRuntime().addShutdownHook(new Thread(BACnet4JFuzzer::printFinalStats));
    }
}

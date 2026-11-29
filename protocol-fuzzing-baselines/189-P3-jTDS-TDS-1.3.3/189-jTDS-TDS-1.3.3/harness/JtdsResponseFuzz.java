package net.sourceforge.jtds.jdbc;

import java.io.File;
import java.io.IOException;

public class JtdsResponseFuzz {
    private static final class InputSocket extends SharedSocket {
        private byte[] packet;

        InputSocket(byte[] packet) {
            super((File) null, 8, Driver.SQLSERVER);
            this.packet = packet;
        }

        @Override
        byte[] getNetPacket(VirtualSocket socket, byte[] buffer) throws IOException {
            byte[] result = new byte[packet.length];
            System.arraycopy(packet, 0, result, 0, packet.length);
            packet = new byte[0];
            return result;
        }
    }

    public static void fuzzerTestOneInput(byte[] input) throws Exception {
        if (input.length > 4096) {
            return;
        }
        byte[] body = input;
        byte[] packet = new byte[8 + body.length];
        packet[0] = (byte) ((input.length > 0 ? input[0] & 3 : 0) + 1);
        packet[1] = 0;
        packet[2] = (byte) ((packet.length >>> 8) & 0xff);
        packet[3] = (byte) (packet.length & 0xff);
        packet[6] = (byte) (input.length > 1 ? input[1] : 0);
        System.arraycopy(body, 0, packet, 8, body.length);

        InputSocket socket = new InputSocket(packet);
        RequestStream request = socket.getRequestStream(512, 38);
        ResponseStream response = socket.getResponseStream(request, 512);
        int count = 0;
        try {
            while (count++ < body.length) {
                response.read();
            }
        } catch (IOException expectedTruncation) {
        }
    }
}

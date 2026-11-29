import java.net.DatagramPacket;
import java.net.DatagramSocket;
import java.net.InetAddress;
import java.net.InetSocketAddress;
import java.net.SocketTimeoutException;
import org.snmp4j.CommunityTarget;
import org.snmp4j.PDU;
import org.snmp4j.Snmp;
import org.snmp4j.TransportMapping;
import org.snmp4j.mp.SnmpConstants;
import org.snmp4j.smi.OID;
import org.snmp4j.smi.OctetString;
import org.snmp4j.smi.UdpAddress;
import org.snmp4j.smi.VariableBinding;
import org.snmp4j.transport.DefaultUdpTransportMapping;

public final class Snmp4jClientHarness {
  private static int skipLength(byte[] packet, int[] offset) {
    if (offset[0] >= packet.length) return -1;
    int first = packet[offset[0]++] & 0xff;
    if ((first & 0x80) == 0) return first;
    int count = first & 0x7f;
    if (count == 0 || count > 4 || count > packet.length - offset[0]) return -1;
    int length = 0;
    while (count-- > 0) length = (length << 8) | (packet[offset[0]++] & 0xff);
    return length;
  }

  private static int requestIdRangeEnd(byte[] packet, int pduStart) {
    int[] offset = {pduStart + 1};
    if (skipLength(packet, offset) < 0 || offset[0] >= packet.length || packet[offset[0]++] != 0x02)
      return -1;
    int idLength = skipLength(packet, offset);
    if (idLength <= 0 || idLength > packet.length - offset[0]) return -1;
    return offset[0] + idLength;
  }

  public static void fuzzerTestOneInput(byte[] input) throws Exception {
    DatagramSocket mock = new DatagramSocket(new InetSocketAddress(InetAddress.getLoopbackAddress(), 0));
    mock.setSoTimeout(500);
    int port = mock.getLocalPort();
    Thread peer = new Thread(() -> {
      try {
        byte[] request = new byte[65507];
        DatagramPacket incoming = new DatagramPacket(request, request.length);
        mock.receive(incoming);
        int length = incoming.getLength();
        int pduStart = -1;
        for (int i = 0; i < length; i++) {
          if ((request[i] & 0xff) == 0xa0) { pduStart = i; break; }
        }
        if (pduStart < 0) return;
        int requestIdEnd = requestIdRangeEnd(request, pduStart);
        if (requestIdEnd < 0) return;
        byte[] response = java.util.Arrays.copyOf(request, length);
        response[pduStart] = (byte) 0xa2;
        for (int i = 0; i < input.length && i < response.length - pduStart; i++) {
          int at = pduStart + i;
          if (at == pduStart || (at >= pduStart + 2 && at < requestIdEnd)) continue;
          response[at] ^= input[i];
          response[pduStart] = (byte) 0xa2;
        }
        DatagramPacket outgoing = new DatagramPacket(response, response.length,
            incoming.getAddress(), incoming.getPort());
        mock.send(outgoing);
      } catch (SocketTimeoutException ignored) {
      } catch (Exception ignored) {
      }
    }, "snmp4j-mock-peer");
    peer.setDaemon(true);
    peer.start();

    TransportMapping<UdpAddress> transport = new DefaultUdpTransportMapping();
    Snmp snmp = new Snmp(transport);
    try {
      snmp.listen();
      CommunityTarget<UdpAddress> target = new CommunityTarget<>();
      target.setCommunity(new OctetString("public"));
      target.setAddress(new UdpAddress("127.0.0.1/" + port));
      target.setVersion(SnmpConstants.version2c);
      target.setRetries(0);
      target.setTimeout(40);
      PDU request = new PDU();
      request.setType(PDU.GET);
      request.add(new VariableBinding(new OID("1.3.6.1.2.1.1.1.0")));
      snmp.send(request, target);
    } finally {
      snmp.close();
      mock.close();
      peer.join(600);
    }
  }
}

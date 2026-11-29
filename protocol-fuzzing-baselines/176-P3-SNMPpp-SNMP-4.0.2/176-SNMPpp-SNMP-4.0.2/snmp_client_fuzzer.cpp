#include <snmp_pp/snmp_pp.h>

#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <thread>
#include <vector>

using namespace Snmp_pp;

static size_t skipLength(const uint8_t *data, size_t size, size_t &offset) {
  if (offset >= size) return 0;
  uint8_t first = data[offset++];
  if ((first & 0x80) == 0) return first;
  size_t count = first & 0x7f;
  if (count == 0 || count > sizeof(size_t) || count > size - offset) return 0;
  size_t value = 0;
  while (count--) value = (value << 8) | data[offset++];
  return value;
}

static void mockAgent(int fd, const uint8_t *input, size_t inputSize) {
  std::array<uint8_t, 65536> packet{};
  sockaddr_in peer{};
  socklen_t peerSize = sizeof(peer);
  ssize_t n = recvfrom(fd, packet.data(), packet.size(), 0,
                       reinterpret_cast<sockaddr *>(&peer), &peerSize);
  if (n <= 0) return;
  size_t size = static_cast<size_t>(n);

  size_t outer = 0;
  if (packet[outer++] != 0x30) return;
  size_t outerLength = skipLength(packet.data(), size, outer);
  if (outerLength == 0 || outerLength > size - outer) return;
  if (outer >= size || packet[outer++] != 0x02) return;
  size_t versionLength = skipLength(packet.data(), size, outer);
  if (versionLength == 0 || versionLength > size - outer) return;
  outer += versionLength;
  if (outer >= size || packet[outer++] != 0x04) return;
  size_t communityLength = skipLength(packet.data(), size, outer);
  if (communityLength > size - outer) return;
  outer += communityLength;
  if (outer >= size || packet[outer] != 0xa0) return;
  size_t pduTag = outer++;
  size_t pduLength = skipLength(packet.data(), size, outer);
  if (pduLength == 0 || pduLength > size - outer) return;
  size_t requestIdTag = outer;
  if (packet[outer++] != 0x02) return;
  size_t requestIdLength = skipLength(packet.data(), size, outer);
  if (requestIdLength == 0 || requestIdLength > size - outer) return;
  outer += requestIdLength;

  packet[pduTag] = 0xa2;
  std::vector<size_t> mutableOffsets;
  for (size_t i = pduTag; i < size; ++i) {
    if (i >= requestIdTag && i < outer) continue;
    mutableOffsets.push_back(i);
  }
  if (inputSize && !mutableOffsets.empty()) {
    size_t count = std::min(inputSize, mutableOffsets.size());
    for (size_t i = 0; i < count; ++i)
      packet[mutableOffsets[i]] ^= input[i];
    packet[pduTag] = 0xa2;
  }
  sendto(fd, packet.data(), size, 0, reinterpret_cast<sockaddr *>(&peer), peerSize);
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
  static const int startupStatus = [] { Snmp::socket_startup(); return 0; }();
  (void)startupStatus;

  int fd = socket(AF_INET, SOCK_DGRAM, 0);
  if (fd < 0) return 0;
  timeval receiveTimeout{1, 0};
  setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &receiveTimeout, sizeof(receiveTimeout));
  sockaddr_in local{};
  local.sin_family = AF_INET;
  local.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  local.sin_port = 0;
  if (bind(fd, reinterpret_cast<sockaddr *>(&local), sizeof(local)) != 0) {
    close(fd);
    return 0;
  }
  socklen_t localSize = sizeof(local);
  if (getsockname(fd, reinterpret_cast<sockaddr *>(&local), &localSize) != 0) {
    close(fd);
    return 0;
  }

  std::thread server(mockAgent, fd, data, size);
  int status = 0;
  UdpAddress address("127.0.0.1");
  address.set_port(ntohs(local.sin_port));
  Snmp snmp(status);
  if (status == SNMP_CLASS_SUCCESS) {
    CTarget target(address);
    target.set_version(version2c);
    target.set_retry(0);
    target.set_timeout(10);
    target.set_readcommunity(OctetStr("public"));
    Pdu pdu;
    Vb vb;
    vb.set_oid(Oid("1.3.6.1.2.1.1.1.0"));
    pdu += vb;
    snmp.get(pdu, target);
  }
  server.join();
  close(fd);
  return 0;
}

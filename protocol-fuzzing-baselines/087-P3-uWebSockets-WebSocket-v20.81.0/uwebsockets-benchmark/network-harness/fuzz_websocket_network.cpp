#include <algorithm>
#include <atomic>
#include <cerrno>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <future>
#include <string>
#include <thread>

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#include "App.h"
#include "libusockets.h"

namespace {
std::atomic<uint64_t> g_upgrades{0};
std::atomic<uint64_t> g_messages{0};
std::atomic<uint64_t> g_connections{0};

struct Server {
  uint16_t port = 0;

  Server() {
    std::promise<uint16_t> ready;
    auto future = ready.get_future();
    std::thread([ready = std::move(ready)]() mutable {
      struct PerSocketData {};
      uWS::App().ws<PerSocketData>("/*", {
          .maxPayloadLength = 16 * 1024,
          .idleTimeout = 30,
          .open = [](auto *) { ++g_upgrades; },
          .message = [](auto *, std::string_view, uWS::OpCode) { ++g_messages; },
          .close = [](auto *, int, std::string_view) { ++g_connections; },
      }).listen("127.0.0.1", 0, [&ready](auto *listen_socket) {
        if (!listen_socket) {
          ready.set_value(0);
          return;
        }
        ready.set_value(static_cast<uint16_t>(us_socket_local_port(
            0, reinterpret_cast<us_socket_t *>(listen_socket))));
      }).run();
    }).detach();
    if (future.wait_for(std::chrono::seconds(5)) != std::future_status::ready) std::abort();
    port = future.get();
    if (port == 0) std::abort();
    std::atexit([] {
      std::fprintf(stderr,
          "DIRECT_PROTOCOL_STATS upgrades=%llu messages=%llu closes=%llu\n",
          static_cast<unsigned long long>(g_upgrades.load()),
          static_cast<unsigned long long>(g_messages.load()),
          static_cast<unsigned long long>(g_connections.load()));
    });
  }
};

Server &server() {
  static Server instance;
  return instance;
}

bool send_all(int fd, const uint8_t *data, size_t size) {
  size_t sent = 0;
  while (sent < size) {
    ssize_t n = ::send(fd, data + sent, size - sent, MSG_NOSIGNAL);
    if (n > 0) { sent += static_cast<size_t>(n); continue; }
    if (n < 0 && errno == EINTR) continue;
    return false;
  }
  return true;
}

void drive(const uint8_t *data, size_t size) {
  if (size == 0 || size > 65536) return;
  auto &s = server();
  int fd = ::socket(AF_INET, SOCK_STREAM | SOCK_CLOEXEC, 0);
  if (fd < 0) return;
  timeval timeout{};
  timeout.tv_usec = 100000;
  (void)::setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
  (void)::setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
  sockaddr_in address{};
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  address.sin_port = htons(s.port);
  if (::connect(fd, reinterpret_cast<sockaddr *>(&address), sizeof(address)) != 0) {
    ::close(fd);
    return;
  }

  static const char handshake[] =
      "GET / HTTP/1.1\r\nHost: localhost\r\nUpgrade: websocket\r\n"
      "Connection: Upgrade\r\nSec-WebSocket-Key: dGhlIHNhbXBsZSBub25jZQ==\r\n"
      "Sec-WebSocket-Version: 13\r\n\r\n";
  if (!send_all(fd, reinterpret_cast<const uint8_t *>(handshake), sizeof(handshake) - 1)) {
    ::close(fd);
    return;
  }
  std::string response;
  char buffer[1024];
  while (response.find("\r\n\r\n") == std::string::npos && response.size() < 8192) {
    ssize_t n = ::recv(fd, buffer, sizeof(buffer), 0);
    if (n > 0) { response.append(buffer, static_cast<size_t>(n)); continue; }
    if (n < 0 && errno == EINTR) continue;
    break;
  }
  if (response.rfind("HTTP/1.1 101", 0) != 0) {
    ::close(fd);
    return;
  }

  // Preserve the upstream harness's one-byte chunk stream while sending only
  // actual RFC 6455 frames to the network service.
  size_t offset = 0;
  while (offset < size) {
    size_t chunk = data[offset++];
    if (chunk == 0) chunk = size - offset;
    else chunk = std::min(chunk, size - offset);
    if (chunk && !send_all(fd, data + offset, chunk)) break;
    offset += chunk;
  }
  (void)::shutdown(fd, SHUT_RDWR);
  ::close(fd);
}
}  // namespace

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
  drive(data, size);
  return 0;
}

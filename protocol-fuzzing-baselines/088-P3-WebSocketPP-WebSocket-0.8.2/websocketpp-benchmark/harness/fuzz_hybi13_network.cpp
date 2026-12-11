// Send every fuzz input over loopback TCP to an actual WebSocket++ server.
#include <atomic>
#include <cerrno>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <thread>

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#include <websocketpp/config/asio_no_tls.hpp>
#include <websocketpp/server.hpp>

namespace {
using server_type = websocketpp::server<websocketpp::config::asio>;

struct server_state {
  server_type server;
  std::thread thread;
  uint16_t port = 0;
  std::atomic<uint64_t> http_requests{0};
  std::atomic<uint64_t> upgrades{0};
  std::atomic<uint64_t> messages{0};

  server_state() {
    server.clear_access_channels(websocketpp::log::alevel::all);
    server.clear_error_channels(websocketpp::log::elevel::all);
    server.init_asio();
    server.set_reuse_addr(true);
    server.set_http_handler([this](websocketpp::connection_hdl) { ++http_requests; });
    server.set_open_handler([this](websocketpp::connection_hdl) { ++upgrades; });
    server.set_message_handler([this](websocketpp::connection_hdl, server_type::message_ptr) {
      ++messages;
    });
    websocketpp::lib::error_code ec;
    server.listen(websocketpp::lib::asio::ip::tcp::endpoint(
        websocketpp::lib::asio::ip::address_v4::loopback(), 0), ec);
    if (ec) std::abort();
    websocketpp::lib::asio::error_code asio_ec;
    port = server.get_local_endpoint(asio_ec).port();
    if (asio_ec) std::abort();
    server.start_accept(ec);
    if (ec) std::abort();
    thread = std::thread([this] { server.run(); });
  }

  ~server_state() {
    websocketpp::lib::error_code ec;
    server.stop_listening(ec);
    server.stop();
    if (thread.joinable()) thread.join();
    std::fprintf(stderr,
        "DIRECT_PROTOCOL_STATS http_requests=%llu upgrades=%llu messages=%llu\n",
        static_cast<unsigned long long>(http_requests.load()),
        static_cast<unsigned long long>(upgrades.load()),
        static_cast<unsigned long long>(messages.load()));
  }
};

server_state &get_server() {
  static server_state instance;
  return instance;
}

void drive_one_input(const uint8_t *data, size_t size) {
  if (size == 0 || size > 65536) return;
  server_state &state = get_server();
  const int fd = ::socket(AF_INET, SOCK_STREAM | SOCK_CLOEXEC, 0);
  if (fd < 0) return;
  timeval timeout{};
  timeout.tv_usec = 50000;
  (void)::setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
  (void)::setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
  sockaddr_in address{};
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  address.sin_port = htons(state.port);
  if (::connect(fd, reinterpret_cast<sockaddr *>(&address), sizeof(address)) != 0) {
    ::close(fd);
    return;
  }
  size_t sent = 0;
  while (sent < size) {
    ssize_t n = ::send(fd, data + sent, size - sent, MSG_NOSIGNAL);
    if (n > 0) { sent += static_cast<size_t>(n); continue; }
    if (n < 0 && errno == EINTR) continue;
    break;
  }
  char response[4096];
  while (::recv(fd, response, sizeof(response), 0) > 0) {}
  ::shutdown(fd, SHUT_RDWR);
  ::close(fd);
}
}  // namespace

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
  drive_one_input(data, size);
  return 0;
}

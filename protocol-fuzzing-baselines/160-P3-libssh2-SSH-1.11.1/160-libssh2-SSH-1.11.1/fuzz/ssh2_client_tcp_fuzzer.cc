#include <arpa/inet.h>
#include <atomic>
#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <netinet/in.h>
#include <poll.h>
#include <sys/socket.h>
#include <fcntl.h>
#include <sys/time.h>
#include <chrono>
#include <unistd.h>
#include <pthread.h>

#include <libssh2.h>

struct PeerArgs {
  int listener;
  const uint8_t *data;
  size_t size;
  size_t sent;
  bool client_banner_valid;
};

static uint64_t g_inputs;
static uint64_t g_peer_connections;
static uint64_t g_peer_bytes;
static uint64_t g_valid_client_banners;
static uint64_t g_handshakes;

static void *serve_one(void *opaque) {
  PeerArgs *args = static_cast<PeerArgs *>(opaque);
  int fd = accept(args->listener, nullptr, nullptr);
  if (fd < 0) return nullptr;

  char banner[256];
  size_t used = 0;
  while (used < sizeof(banner)) {
    char byte;
    ssize_t n = recv(fd, &byte, 1, 0);
    if (n <= 0) break;
    banner[used++] = byte;
    if (byte == '\n') break;
  }
  args->client_banner_valid =
      used >= 8 && std::memcmp(banner, "SSH-2.0-", 8) == 0;

  size_t off = 0;
  while (off < args->size) {
    ssize_t n = send(fd, args->data + off, args->size - off, MSG_NOSIGNAL);
    if (n <= 0) break;
    off += static_cast<size_t>(n);
  }
  args->sent = off;
  shutdown(fd, SHUT_WR);
  close(fd);
  return nullptr;
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
  ++g_inputs;
  const uint64_t handshakes_before = g_handshakes;
  int listener = -1;
  int client = -1;
  pthread_t peer_thread;
  bool peer_started = false;
  bool initialized = false;
  LIBSSH2_SESSION *session = nullptr;
  PeerArgs args{};
  int one = 1;
  sockaddr_in addr{};
  socklen_t addr_len = sizeof(addr);

  if (libssh2_init(0) != 0) goto cleanup;
  initialized = true;

  listener = socket(AF_INET, SOCK_STREAM, 0);
  if (listener < 0) goto cleanup;
  setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  addr.sin_port = 0;
  if (bind(listener, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) != 0 ||
      listen(listener, 1) != 0)
    goto cleanup;
  if (getsockname(listener, reinterpret_cast<sockaddr *>(&addr), &addr_len) != 0)
    goto cleanup;

  args.listener = listener;
  args.data = data;
  args.size = size;
  args.sent = 0;
  args.client_banner_valid = false;
  if (pthread_create(&peer_thread, nullptr, serve_one, &args) != 0) goto cleanup;
  peer_started = true;

  client = socket(AF_INET, SOCK_STREAM, 0);
  if (client < 0) goto cleanup;
  if (connect(client, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) != 0)
    goto cleanup;
  fcntl(client, F_SETFL, fcntl(client, F_GETFL, 0) | O_NONBLOCK);

  session = libssh2_session_init();
  if (session) {
    libssh2_session_set_blocking(session, 0);
    const auto deadline = std::chrono::steady_clock::now() +
                          std::chrono::milliseconds(500);
    for (;;) {
      int rc = libssh2_session_handshake(session, client);
      if (rc == 0) { ++g_handshakes; break; }
      if (rc != LIBSSH2_ERROR_EAGAIN) break;
      pollfd pfd{client, static_cast<short>(POLLIN | POLLOUT), 0};
      if (poll(&pfd, 1, 10) < 0 && errno != EINTR) break;
      if (std::chrono::steady_clock::now() >= deadline) break;
    }
  }

cleanup:
  if (session) libssh2_session_free(session);
  if (client >= 0) close(client);
  if (peer_started) {
    pthread_join(peer_thread, nullptr);
    ++g_peer_connections;
    g_peer_bytes += args.sent;
    if (args.client_banner_valid) ++g_valid_client_banners;
  }
  if (listener >= 0) close(listener);
  if (initialized) libssh2_exit();
  const char *stats_path = std::getenv("SSH2_TCP_STATS_FILE");
  if (stats_path) {
    int stats_fd = open(stats_path, O_WRONLY | O_CREAT | O_APPEND, 0600);
    if (stats_fd >= 0) {
      char line[160];
      int length = std::snprintf(line, sizeof(line), "%llu %llu %llu %llu %llu\n",
          1ULL,
          static_cast<unsigned long long>(peer_started ? 1 : 0),
          static_cast<unsigned long long>(args.client_banner_valid ? 1 : 0),
          static_cast<unsigned long long>(args.sent),
          static_cast<unsigned long long>(g_handshakes - handshakes_before));
      if (length > 0) (void)write(stats_fd, line, static_cast<size_t>(length));
      close(stats_fd);
    }
  }
  return 0;
}

__attribute__((destructor)) static void report_tcp_peer_stats() {
  std::fprintf(stderr,
               "TCP_PEER_STATS inputs=%llu connections=%llu client_banners=%llu bytes_sent=%llu handshakes=%llu\n",
               static_cast<unsigned long long>(g_inputs),
               static_cast<unsigned long long>(g_peer_connections),
               static_cast<unsigned long long>(g_valid_client_banners),
               static_cast<unsigned long long>(g_peer_bytes),
               static_cast<unsigned long long>(g_handshakes));
}

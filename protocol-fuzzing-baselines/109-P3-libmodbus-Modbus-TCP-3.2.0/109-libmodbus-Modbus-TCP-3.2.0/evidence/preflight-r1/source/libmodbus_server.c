#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <poll.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <modbus/modbus.h>
#include <modbus/modbus-tcp.h>

static volatile sig_atomic_t running = 1;
static volatile sig_atomic_t active_client = -1;
static void on_signal(int signo) { (void)signo; running = 0; if (active_client >= 0) shutdown((int)active_client, SHUT_RDWR); }

int main(int argc, char **argv) {
  int port = 1502, listener, rc = 1;
  modbus_t *ctx = NULL;
  modbus_mapping_t *mapping = NULL;
  uint8_t query[MODBUS_TCP_MAX_ADU_LENGTH];
  struct sigaction sa;
  if (argc == 2 && !strcmp(argv[1], "--version")) {
    printf("libmodbus %u.%u.%u\n", libmodbus_version_major,
           libmodbus_version_minor, libmodbus_version_micro);
    return 0;
  }
  if (argc == 3 && !strcmp(argv[1], "--port")) port = atoi(argv[2]);
  if (port < 1 || port > 65535) { fprintf(stderr, "invalid port\n"); return 2; }
  memset(&sa, 0, sizeof(sa)); sa.sa_handler = on_signal; sigemptyset(&sa.sa_mask);
  sigaction(SIGINT, &sa, NULL); sigaction(SIGTERM, &sa, NULL);
  ctx = modbus_new_tcp("127.0.0.1", port);
  if (!ctx) { perror("modbus_new_tcp"); goto done; }
  if (modbus_set_indication_timeout(ctx, 0, 250000) == -1) { perror("modbus_set_indication_timeout"); goto done; }
  mapping = modbus_mapping_new(128, 128, 128, 128);
  if (!mapping) { fprintf(stderr, "modbus_mapping_new: %s\n", modbus_strerror(errno)); goto done; }
  for (int i = 0; i < 128; i++) mapping->tab_registers[i] = (uint16_t)i;
  listener = modbus_tcp_listen(ctx, 8);
  if (listener == -1) { fprintf(stderr, "modbus_tcp_listen: %s\n", modbus_strerror(errno)); goto done; }
  rc = 0;
  while (running) {
    struct pollfd pfd = { .fd = listener, .events = POLLIN };
    int ready = poll(&pfd, 1, 250);
    if (ready < 0) { if (errno == EINTR) continue; perror("poll"); rc = 1; break; }
    if (!ready) continue;
    int client = accept(listener, NULL, NULL);
    if (client < 0) { if (errno == EINTR || errno == EAGAIN) continue; perror("accept"); rc = 1; break; }
    active_client = client;
    modbus_set_socket(ctx, client);
    while (running) {
      int n = modbus_receive(ctx, query);
      if (n > 0) {
        if (modbus_reply(ctx, query, n, mapping) == -1) {
          fprintf(stderr, "modbus_reply: %s\n", modbus_strerror(errno)); break;
        }
      } else {
        if (errno != ETIMEDOUT && errno != EAGAIN && errno != EINTR && errno != ECONNRESET)
          fprintf(stderr, "modbus_receive: %s\n", modbus_strerror(errno));
        break;
      }
    }
    modbus_set_socket(ctx, -1);
    close(client); active_client = -1;
  }
  close(listener);
done:
  if (mapping) modbus_mapping_free(mapping);
  if (ctx) modbus_free(ctx);
  return rc;
}

#!/usr/bin/env python3
"""Turn the generated FreeRADIUS protocol fuzzer into a loopback TCP driver."""
from pathlib import Path

path = Path("src/fuzzer/fuzzer_tacacs.c")
source = path.read_text()
declaration = "#include <freeradius-devel/fuzzer/common.h>\n"
if source.count(declaration) != 1:
    raise SystemExit("unexpected generated fuzzer source: common include marker")
source = source.replace(
    declaration,
    declaration
    + "\n#include <arpa/inet.h>\n#include <errno.h>\n#include <netinet/in.h>\n"
    + "#include <stdatomic.h>\n#include <sys/socket.h>\n"
    + "#include <unistd.h>\n"
    + "\nstatic _Atomic unsigned long long tacacs_decoded;\n"
    + "static _Atomic unsigned long long tacacs_rejected;\n"
    + "static int tacacs_tcp_server_start(void);\n",
    1,
)
function = "int LLVMFuzzerTestOneInput(const uint8_t *buf, size_t len)\n{"
if source.count(function) != 1:
    raise SystemExit("unexpected generated fuzzer source: test callback marker")
source = source.replace(
    function,
    "static int tacacs_decode_input(const uint8_t *buf, size_t len)\n{",
    1,
)
decode_call = "\tif (tp_decode->func(ctx, &vps, buf, len, decode_ctx) < 0) goto cleanup;"
if source.count(decode_call) != 1:
    raise SystemExit("unexpected generated fuzzer source: decoder call marker")
source = source.replace(
    decode_call,
    "\tif (tp_decode->func(ctx, &vps, buf, len, decode_ctx) < 0) {\n"
    + "\t\tatomic_fetch_add(&tacacs_rejected, 1);\n\t\tgoto cleanup;\n\t}\n"
    + "\tatomic_fetch_add(&tacacs_decoded, 1);",
    1,
)
# The fuzzer runtime always calls LLVMFuzzerInitialize before the first input;
# recursively reinitializing the harness from the decoder breaks persistent TCP
# endpoint state after valid frames.
recursive_init = "\tif (!dict) LLVMFuzzerInitialize(NULL, NULL);\n"
if source.count(recursive_init) != 1:
    raise SystemExit("unexpected generated fuzzer source: recursive initializer marker")
source = source.replace(recursive_init, "", 1)
initialize = "\tif (fuzzer_common_init(argc, argv, true) < 0) fr_exit_now(EXIT_FAILURE);\n\n\treturn 1;"
if source.count(initialize) != 1:
    raise SystemExit("unexpected generated fuzzer source: initializer marker")
source = source.replace(
    initialize,
    "\tif (fuzzer_common_init(argc, argv, true) < 0) fr_exit_now(EXIT_FAILURE);\n"
    + "\tif (tacacs_tcp_server_start() < 0) fr_exit_now(EXIT_FAILURE);\n\n\treturn 1;",
    1,
)
source += r'''

static _Atomic int tacacs_listener = -1;
static _Atomic int tacacs_client = -1;
static _Atomic int tacacs_server = -1;
static _Atomic unsigned long long tacacs_accepted;
static _Atomic unsigned long long tacacs_tcp_frames;

static int tacacs_read_all(int fd, uint8_t *buffer, size_t length)
{
	size_t offset = 0;
	while (offset < length) {
		ssize_t count = recv(fd, buffer + offset, length - offset, 0);
		if (count == 0) return -1;
		if (count < 0) {
			if (errno == EINTR) continue;
			return -1;
		}
		offset += (size_t)count;
	}
	return 0;
}

static int tacacs_write_all(int fd, uint8_t const *buffer, size_t length)
{
	size_t offset = 0;
	while (offset < length) {
		ssize_t count = send(fd, buffer + offset, length - offset, MSG_NOSIGNAL);
		if (count < 0) {
			if (errno == EINTR) continue;
			return -1;
		}
		offset += (size_t)count;
	}
	return 0;
}

static int tacacs_tcp_server_start(void)
{
	int listener;
	int client;
	int server;
	struct sockaddr_in address = { 0 };
	socklen_t address_length = sizeof(address);
	listener = socket(AF_INET, SOCK_STREAM, 0);
	if (listener < 0) return -1;
	address.sin_family = AF_INET;
	address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	address.sin_port = 0;
	if (bind(listener, (struct sockaddr *)&address, sizeof(address)) < 0 ||
	    listen(listener, 128) < 0 ||
	    getsockname(listener, (struct sockaddr *)&address, &address_length) < 0) {
		close(listener);
		return -1;
	}
	atomic_store(&tacacs_listener, listener);
	client = socket(AF_INET, SOCK_STREAM, 0);
	if (client < 0 || connect(client, (struct sockaddr *)&address, sizeof(address)) < 0) {
		if (client >= 0) close(client);
		close(listener);
		return -1;
	}
	atomic_store(&tacacs_client, client);
	server = accept(listener, NULL, NULL);
	if (server < 0) {
		close(client);
		close(listener);
		return -1;
	}
	atomic_store(&tacacs_server, server);
	atomic_fetch_add(&tacacs_accepted, 1);
	return 0;
}

int LLVMFuzzerTestOneInput(const uint8_t *buf, size_t len)
{
	int client = atomic_load(&tacacs_client);
	int server = atomic_load(&tacacs_server);
	uint8_t *packet;
	int result;
	uint32_t network_length;
	uint32_t response;
	if (len > 65535) return 0;
	if (client < 0 || server < 0) abort();
	network_length = htonl((uint32_t)len);
	if (tacacs_write_all(client, (uint8_t const *)&network_length, sizeof(network_length)) < 0 ||
	    tacacs_write_all(client, buf, len) < 0 ||
	    tacacs_read_all(server, (uint8_t *)&network_length, sizeof(network_length)) < 0) abort();
	len = ntohl(network_length);
	if (len > 65535) abort();
	packet = malloc(len == 0 ? 1 : len);
	if (!packet) abort();
	if (tacacs_read_all(server, packet, len) < 0) abort();
	atomic_fetch_add(&tacacs_tcp_frames, 1);
	result = tacacs_decode_input(packet, len);
	free(packet);
	response = htonl((uint32_t)result);
	if (tacacs_write_all(server, (uint8_t const *)&response, sizeof(response)) < 0 ||
	    tacacs_read_all(client, (uint8_t *)&response, sizeof(response)) < 0) abort();
	return 0;
}

__attribute__((destructor)) static void tacacs_tcp_report(void)
{
	int listener = atomic_exchange(&tacacs_listener, -1);
	int client = atomic_exchange(&tacacs_client, -1);
	int server = atomic_exchange(&tacacs_server, -1);
	if (client >= 0) close(client);
	if (server >= 0) close(server);
	if (listener >= 0) close(listener);
	fprintf(stderr, "TCP_INGRESS connections=%llu frames=%llu decoded=%llu rejected=%llu\n",
		atomic_load(&tacacs_accepted), atomic_load(&tacacs_tcp_frames), atomic_load(&tacacs_decoded),
		atomic_load(&tacacs_rejected));
}
'''
path.write_text(source)
print(f"installed TCP ingress wrapper in {path}")

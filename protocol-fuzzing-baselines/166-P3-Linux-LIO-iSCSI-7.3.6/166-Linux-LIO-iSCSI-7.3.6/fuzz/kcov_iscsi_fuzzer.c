#define _GNU_SOURCE
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <linux/kcov.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/mount.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

#define KCOV_TRACE_SIZE (1u << 16)
#define MAX_INPUT 2048
#define MAX_CORPUS 512
#define PC_MAP_SIZE (1u << 18)
#define KCOV_SUBSYSTEM_ISCSI (2ull << 56)

struct input {
	uint32_t size;
	uint32_t payload_size;
	uint8_t data[MAX_INPUT];
};

static unsigned long *cover;
static uint8_t seen[PC_MAP_SIZE];
static struct input corpus[MAX_CORPUS];
static unsigned corpus_count;
static unsigned long executions;
static unsigned long new_edges;
static unsigned long accepted;
static unsigned long rejected;
static unsigned long response_bytes;
static unsigned long login_responses;
static unsigned long covered_entries;
static unsigned long max_entries;
static uint32_t rng = 0x9e3779b9;

static uint32_t rand32(void)
{
	rng ^= rng << 13;
	rng ^= rng >> 17;
	rng ^= rng << 5;
	return rng;
}

static void set_data_length(struct input *in)
{
	if (in->size < 48)
		in->size = 48;
	uint32_t n = in->payload_size;
	in->data[5] = (n >> 16) & 0xff;
	in->data[6] = (n >> 8) & 0xff;
	in->data[7] = n & 0xff;
}

static void make_seed(struct input *in)
{
	static const uint8_t text[] =
		"InitiatorName=iqn.2026-11.local.codex:initiator\0"
		"SessionType=Normal\0"
		"TargetName=iqn.2026-11.local.codex:lio\0";
	memset(in, 0, sizeof(*in));
	in->payload_size = sizeof(text) - 1;
	in->size = 48 + in->payload_size;
	in->data[0] = 0x43;
	in->data[1] = 0;
	memcpy(in->data + 8, "\x80\0\0\0\0\1", 6);
	in->data[19] = 1;
	in->data[27] = 1;
	memcpy(in->data + 48, text, sizeof(text) - 1);
	while (in->size % 4)
		in->data[in->size++] = 0;
	set_data_length(in);
}

static void mutate(struct input *out, const struct input *base)
{
	*out = *base;
	unsigned changes = 1 + rand32() % 8;
	for (unsigned i = 0; i < changes; i++) {
		unsigned at = rand32() % out->size;
		switch (rand32() % 5) {
		case 0: out->data[at] ^= 1u << (rand32() & 7); break;
		case 1: out->data[at] = (uint8_t)rand32(); break;
		case 2: out->data[at] = 0; break;
		case 3: out->data[at] = '='; break;
		default: out->data[at] = ';'; break;
		}
	}
	if ((rand32() & 7) == 0 && out->size + 1 < MAX_INPUT) {
		unsigned at = 48 + rand32() % (out->payload_size + 1);
		memmove(out->data + at + 1, out->data + at,
			48 + out->payload_size - at);
		out->data[at] = (uint8_t)rand32();
		out->payload_size++;
	}
	if ((rand32() & 7) == 0 && out->payload_size > 0) {
		unsigned at = 48 + rand32() % out->payload_size;
		memmove(out->data + at, out->data + at + 1,
			48 + out->payload_size - at - 1);
		out->payload_size--;
	}
	out->size = 48 + out->payload_size;
	while (out->size % 4 && out->size < MAX_INPUT)
		out->data[out->size++] = 0;
	set_data_length(out);
}

static int run_one(const struct input *in)
{
	struct sockaddr_in addr = {.sin_family = AF_INET, .sin_port = htons(3261)};
	int fd = socket(AF_INET, SOCK_STREAM | SOCK_CLOEXEC, 0);
	if (fd < 0)
		return -1;
	addr.sin_addr.s_addr = inet_addr("10.0.2.2");
	struct timeval timeout = {.tv_sec = 1, .tv_usec = 0};
	setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
	setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
	if (connect(fd, (struct sockaddr *)&addr, sizeof(addr))) {
		close(fd);
		return -1;
	}
	size_t sent = 0;
	while (sent < in->size) {
		ssize_t n = send(fd, in->data + sent, in->size - sent, MSG_NOSIGNAL);
		if (n <= 0)
			break;
		sent += n;
	}
	uint8_t response[4096];
	ssize_t n = recv(fd, response, sizeof(response), 0);
	if (n > 0) {
		response_bytes += n;
		if (response[0] == 0x23)
			login_responses++;
	}
	int ok = n > 0 && response[0] == 0x23;
	close(fd);
	return ok;
}

static void save_input(unsigned id, const struct input *in)
{
	char path[64];
	snprintf(path, sizeof(path), "/mnt/hostshare/iscsi-corpus/%06u", id);
	int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0644);
	if (fd >= 0) {
		(void)write(fd, in->data, in->size);
		close(fd);
	}
}

static unsigned check_coverage(void)
{
	unsigned long count = __atomic_load_n(&cover[0], __ATOMIC_RELAXED);
	if (count >= KCOV_TRACE_SIZE)
		count = KCOV_TRACE_SIZE - 1;
	unsigned fresh = 0;
	for (unsigned long i = 1; i <= count; i++) {
		uint64_t pc = cover[i];
		unsigned slot = (unsigned)((pc >> 4) ^ (pc >> 17)) & (PC_MAP_SIZE - 1);
		if (!seen[slot]) {
			seen[slot] = 1;
			fresh++;
		}
	}
	return fresh;
}

static void report(unsigned seconds)
{
	printf("KCOV_FUZZ seconds=%u executions=%lu covered_entries=%lu max_entries=%lu new_pcs=%lu corpus=%u accepted=%lu rejected=%lu response_bytes=%lu login_responses=%lu\n",
		seconds, executions, covered_entries, max_entries, new_edges, corpus_count, accepted, rejected, response_bytes, login_responses);
	fflush(stdout);
}

int main(int argc, char **argv)
{
	unsigned duration = argc > 1 ? strtoul(argv[1], NULL, 10) : 30;
	if (argc > 2) {
		char *end = NULL;
		unsigned long long requested_seed = strtoull(argv[2], &end, 10);
		if (!end || *end || requested_seed > UINT32_MAX) {
			fprintf(stderr, "seed must be an integer from 0 through %u\n", UINT32_MAX);
			return 64;
		}
		rng = (uint32_t)requested_seed ^ 0x9e3779b9u;
		if (!rng)
			rng = 0x6d2b79f5u;
	}
	mkdir("/sys/kernel/debug", 0755);
	if (mount("debugfs", "/sys/kernel/debug", "debugfs", 0, NULL) && errno != EBUSY) {
		perror("mount debugfs");
		return 2;
	}
	int fd = open("/sys/kernel/debug/kcov", O_RDWR | O_CLOEXEC);
	if (fd < 0 || ioctl(fd, KCOV_INIT_TRACE, (unsigned long)KCOV_TRACE_SIZE)) {
		perror("KCOV_INIT_TRACE");
		return 2;
	}
	cover = mmap(NULL, KCOV_TRACE_SIZE * sizeof(unsigned long), PROT_READ | PROT_WRITE,
		MAP_SHARED, fd, 0);
	if (cover == MAP_FAILED) {
		perror("mmap KCOV");
		return 2;
	}
	struct {
		struct kcov_remote_arg header;
		uint64_t handles[1];
	} arg = {
		.header = {
			.trace_mode = 0,
			.area_size = KCOV_TRACE_SIZE,
			.num_handles = 1,
		},
		.handles = {KCOV_SUBSYSTEM_ISCSI | 1},
	};
	if (ioctl(fd, KCOV_REMOTE_ENABLE, &arg)) {
		perror("KCOV_REMOTE_ENABLE");
		return 2;
	}
	if (mkdir("/mnt/hostshare/iscsi-corpus", 0755) && errno != EEXIST) {
		perror("mkdir corpus");
		return 2;
	}
	make_seed(&corpus[0]);
	corpus_count = 1;
	save_input(0, &corpus[0]);
	time_t start = time(NULL), last_report = start;
	while ((unsigned)(time(NULL) - start) < duration) {
		struct input current;
		if (!executions)
			current = corpus[0];
		else
			mutate(&current, &corpus[rand32() % corpus_count]);
		__atomic_store_n(&cover[0], 0, __ATOMIC_RELAXED);
		int result = run_one(&current);
		if (result > 0)
			accepted++;
		else
			rejected++;
		usleep(1000);
		unsigned long entries = __atomic_load_n(&cover[0], __ATOMIC_RELAXED);
		covered_entries += entries;
		if (entries > max_entries)
			max_entries = entries;
		unsigned fresh = check_coverage();
		if (fresh) {
			new_edges += fresh;
			if (corpus_count < MAX_CORPUS) {
				corpus[corpus_count] = current;
				save_input(corpus_count, &current);
				corpus_count++;
			}
		}
		executions++;
		if (time(NULL) != last_report) {
			last_report = time(NULL);
			report((unsigned)(last_report - start));
		}
	}
	report(duration);
	unsigned replay_ok = 0;
	unsigned long replay_entries = 0;
	for (unsigned i = 0; i < corpus_count; i++) {
		__atomic_store_n(&cover[0], 0, __ATOMIC_RELAXED);
		if (run_one(&corpus[i]) > 0)
			replay_ok++;
		replay_entries += __atomic_load_n(&cover[0], __ATOMIC_RELAXED);
	}
	printf("KCOV_REPLAY inputs=%u accepted=%u covered_entries=%lu\n",
		corpus_count, replay_ok, replay_entries);
	fflush(stdout);
	ioctl(fd, KCOV_DISABLE, 0);
	munmap(cover, KCOV_TRACE_SIZE * sizeof(unsigned long));
	close(fd);
	return 0;
}

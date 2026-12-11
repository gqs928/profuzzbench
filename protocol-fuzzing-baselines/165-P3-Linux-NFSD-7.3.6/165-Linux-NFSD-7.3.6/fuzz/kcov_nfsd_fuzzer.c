#define _GNU_SOURCE
#include <arpa/inet.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <linux/kcov.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

#define TRACE_SIZE (1u << 16)
#define MAX_PACKET 2048
#define MAX_CORPUS 512
#define PC_MAP_SIZE (1u << 18)
#define RPC_HEADER 72
#define REMOTE_HANDLE 165ull

struct sample {
	uint32_t size;
	uint8_t data[MAX_PACKET];
};

static unsigned long *cover;
static uint8_t seen[PC_MAP_SIZE];
static struct sample corpus[MAX_CORPUS];
static unsigned corpus_count;
static unsigned long executions;
static unsigned long new_pcs;
static unsigned long covered_entries;
static unsigned long responses;
static uint32_t rng = 0x9e3779b9;

static uint32_t rand32(void)
{
	rng ^= rng << 13;
	rng ^= rng >> 17;
	rng ^= rng << 5;
	return rng;
}

static void put32(uint8_t *p, uint32_t v)
{
	p[0] = (uint8_t)(v >> 24);
	p[1] = (uint8_t)(v >> 16);
	p[2] = (uint8_t)(v >> 8);
	p[3] = (uint8_t)v;
}

static uint32_t get32(const uint8_t *p)
{
	return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
		((uint32_t)p[2] << 8) | p[3];
}

static size_t padded(size_t n)
{
	return (n + 3u) & ~3u;
}

static void make_rpc_header(uint8_t *p, uint32_t xid, uint32_t program,
			    uint32_t version, uint32_t procedure)
{
	put32(p + 0, xid);
	put32(p + 4, 0);
	put32(p + 8, 2);
	put32(p + 12, program);
	put32(p + 16, version);
	put32(p + 20, procedure);
	put32(p + 24, 1);                /* AUTH_SYS */
	put32(p + 28, 32);
	put32(p + 32, 1);                /* stamp */
	put32(p + 36, 9);                /* machine name length */
	memcpy(p + 40, "fuzzbench", 9);
	put32(p + 52, 0);                /* uid */
	put32(p + 56, 0);                /* gid */
	put32(p + 60, 0);                /* no supplemental groups */
	put32(p + 64, 0);                /* AUTH_NULL verifier */
	put32(p + 68, 0);
}

static struct sample make_seed(const uint8_t *fh, uint32_t fh_len)
{
	struct sample s = {0};
	make_rpc_header(s.data, 2, 100003, 3, 1);
	put32(s.data + RPC_HEADER, fh_len);
	memcpy(s.data + RPC_HEADER + 4, fh, fh_len);
	s.size = (uint32_t)(RPC_HEADER + 4 + padded(fh_len));
	return s;
}

static void mutate(struct sample *out, const struct sample *base)
{
	*out = *base;
	unsigned changes = 1 + rand32() % 6;
	for (unsigned i = 0; i < changes; i++) {
		if ((rand32() & 3) == 0) {
			put32(out->data + 20, rand32() % 22);
			continue;
		}
		unsigned at = RPC_HEADER + rand32() % (out->size - RPC_HEADER);
		switch (rand32() % 5) {
		case 0: out->data[at] ^= (uint8_t)(1u << (rand32() & 7)); break;
		case 1: out->data[at] = (uint8_t)rand32(); break;
		case 2: out->data[at] = 0; break;
		case 3: out->data[at] = 1; break;
		default: out->data[at] = (uint8_t)(rand32() % 32); break;
		}
	}
	put32(out->data, rand32());
}

static ssize_t read_all(int sock, uint8_t *buf, size_t len)
{
	size_t got = 0;
	while (got < len) {
		ssize_t n = recv(sock, buf + got, len - got, 0);
		if (n <= 0)
			return -1;
		got += (size_t)n;
	}
	return (ssize_t)got;
}

static int rpc_tcp_call(uint16_t port, const uint8_t *request,
			 size_t request_size, uint8_t *reply, size_t reply_cap)
{
	struct sockaddr_in addr = {
		.sin_family = AF_INET,
		.sin_port = htons(port),
		.sin_addr.s_addr = htonl(INADDR_LOOPBACK),
	};
	int sock = socket(AF_INET, SOCK_STREAM | SOCK_CLOEXEC, 0);
	if (sock < 0)
		return -1;
	int bound = 0;
	for (unsigned i = 0; i < 224; i++) {
		struct sockaddr_in local = {
			.sin_family = AF_INET,
			.sin_port = htons(800 + ((rand32() + i) % 224)),
			.sin_addr.s_addr = htonl(INADDR_LOOPBACK),
		};
		if (!bind(sock, (struct sockaddr *)&local, sizeof(local))) {
			bound = 1;
			break;
		}
	}
	if (!bound) {
		perror("bind secure NFSD client port");
		close(sock);
		return -1;
	}
	uint8_t framed[MAX_PACKET + 4];
	struct timeval tv = {.tv_sec = 2, .tv_usec = 0};
	setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
	setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
	if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
		close(sock);
		return -1;
	}
	put32(framed, 0x80000000u | (uint32_t)request_size);
	memcpy(framed + 4, request, request_size);
	size_t framed_size = request_size + 4, sent = 0;
	while (sent < framed_size) {
		ssize_t n = send(sock, framed + sent, framed_size - sent, 0);
		if (n <= 0)
			break;
		sent += (size_t)n;
	}
	if (sent != framed_size) {
		perror("NFS RPC I/O");
		close(sock);
		return -1;
	}
	size_t response_size = 0;
	uint8_t marker[4];
	if (read_all(sock, marker, sizeof(marker)) == sizeof(marker)) {
		uint32_t fragment = get32(marker) & 0x7fffffff;
		if (fragment > 0 && fragment <= reply_cap &&
		    read_all(sock, reply, fragment) == (ssize_t)fragment)
			response_size = fragment;
	}
	struct linger reset = {.l_onoff = 1, .l_linger = 0};
	setsockopt(sock, SOL_SOCKET, SO_LINGER, &reset, sizeof(reset));
	close(sock);
	return (int)response_size;
}

static int send_one(const struct sample *s)
{
	uint8_t reply[4096];
	int n = rpc_tcp_call(2049, s->data, s->size, reply, sizeof(reply));
	if (n > 0)
		responses++;
	return n > 0;
}

static int mount_get_fh(uint8_t *fh, uint32_t *fh_len)
{
	uint8_t request[128] = {0}, reply[4096] = {0};
	make_rpc_header(request, 0x4d4e5401, 100005, 3, 1);
	put32(request + RPC_HEADER, 7);
	memcpy(request + RPC_HEADER + 4, "/export", 7);
	int n = rpc_tcp_call(20048, request, RPC_HEADER + 4 + padded(7),
			     reply, sizeof(reply));
	if (n < 0 || n < 28 || get32(reply + 0) != 0x4d4e5401 ||
	    get32(reply + 4) != 1 || get32(reply + 8) != 0)
		return -1;
	size_t pos = 12;
	uint32_t verifier_len = get32(reply + pos + 4);
	if (verifier_len > (uint32_t)n || pos + 8 + padded(verifier_len) + 12 > (size_t)n)
		return -1;
	pos += 8 + padded(verifier_len);
	if (pos + 12 > (size_t)n || get32(reply + pos) != 0)
		return -1;
	pos += 4;
	if (get32(reply + pos) != 0)
		return -1;
	pos += 4;
	uint32_t len = get32(reply + pos);
	pos += 4;
	if (!len || len > 64 || pos + padded(len) > (size_t)n)
		return -1;
	memcpy(fh, reply + pos, len);
	*fh_len = len;
	return 0;
}

static unsigned collect_coverage(void)
{
	unsigned long count = __atomic_load_n(&cover[0], __ATOMIC_RELAXED);
	if (count >= TRACE_SIZE)
		count = TRACE_SIZE - 1;
	covered_entries += count;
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

static void save_sample(const char *dir, unsigned id, const struct sample *s)
{
	char path[256];
	snprintf(path, sizeof(path), "%s/%06u", dir, id);
	int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0644);
	if (fd >= 0) {
		(void)write(fd, s->data, s->size);
		close(fd);
	}
}

static int load_sample(const char *path, struct sample *s)
{
	int fd = open(path, O_RDONLY | O_CLOEXEC);
	if (fd < 0)
		return -1;
	ssize_t n = read(fd, s->data, sizeof(s->data));
	close(fd);
	if (n < RPC_HEADER || n > MAX_PACKET)
		return -1;
	s->size = (uint32_t)n;
	return 0;
}

static int compare_names(const void *a, const void *b)
{
	const char *const *left = a;
	const char *const *right = b;
	return strcmp(*left, *right);
}

static int setup_kcov(void)
{
	int fd = open("/sys/kernel/debug/kcov", O_RDWR | O_CLOEXEC);
	if (fd < 0 || ioctl(fd, KCOV_INIT_TRACE, (unsigned long)TRACE_SIZE)) {
		perror("KCOV_INIT_TRACE");
		return -1;
	}
	cover = mmap(NULL, TRACE_SIZE * sizeof(unsigned long),
		     PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	if (cover == MAP_FAILED) {
		perror("mmap KCOV");
		return -1;
	}
	struct kcov_remote_arg arg = {
		.trace_mode = KCOV_TRACE_PC,
		.area_size = TRACE_SIZE,
		.num_handles = 0,
		.common_handle = REMOTE_HANDLE,
	};
	if (ioctl(fd, KCOV_REMOTE_ENABLE, &arg)) {
		perror("KCOV_REMOTE_ENABLE");
		return -1;
	}
	return 0;
}

static int replay_directory(const char *dir)
{
	DIR *dp = opendir(dir);
	if (!dp)
		return 2;
	char *names[MAX_CORPUS];
	unsigned name_count = 0;
	struct dirent *entry;
	while ((entry = readdir(dp))) {
		if (entry->d_name[0] == '.')
			continue;
		if (name_count == MAX_CORPUS) {
			closedir(dp);
			for (unsigned i = 0; i < name_count; i++)
				free(names[i]);
			fprintf(stderr, "NFSD_REPLAY corpus exceeds limit=%u\n", MAX_CORPUS);
			return 2;
		}
		names[name_count] = strdup(entry->d_name);
		if (!names[name_count]) {
			closedir(dp);
			for (unsigned i = 0; i < name_count; i++)
				free(names[i]);
			return 2;
		}
		name_count++;
	}
	closedir(dp);
	qsort(names, name_count, sizeof(names[0]), compare_names);
	char path[512];
	unsigned total = 0, answered = 0, parsed = 0;
	for (unsigned i = 0; i < name_count; i++) {
		if (snprintf(path, sizeof(path), "%s/%s", dir, names[i]) >= (int)sizeof(path)) {
			free(names[i]);
			continue;
		}
		struct sample s;
		if (load_sample(path, &s)) {
			free(names[i]);
			continue;
		}
		parsed++;
		int rc = send_one(&s);
		if (rc > 0)
			answered++;
		collect_coverage();
		total++;
		free(names[i]);
	}
	printf("NFSD_REPLAY files=%u parsed=%u responses=%u coverage_entries=%lu\n",
		total, parsed, answered, covered_entries);
	return total && total == parsed ? 0 : 1;
}

static int smoke(unsigned runs)
{
	uint8_t fh[64];
	uint32_t fh_len;
	if (mount_get_fh(fh, &fh_len)) {
		fprintf(stderr, "NFSD_MOUNT_PROBE failed during smoke\n");
		return 1;
	}
	struct sample seed = make_seed(fh, fh_len);
	unsigned ok = 0;
	for (unsigned i = 0; i < runs; i++) {
		if (send_one(&seed) > 0)
			ok++;
		collect_coverage();
	}
	printf("NFSD_SMOKE runs=%u responses=%u\n", runs, ok);
	return ok == runs ? 0 : 1;
}

int main(int argc, char **argv)
{
	if (setup_kcov())
		return 2;
	uint8_t fh[64];
	uint32_t fh_len;
	if (mount_get_fh(fh, &fh_len)) {
		fprintf(stderr, "NFSD_MOUNT_PROBE failed: no NFSv3 filehandle\n");
		return 3;
	}
	printf("NFSD_MOUNT_PROBE status=0 filehandle_bytes=%u\n", fh_len);
	struct sample seed = make_seed(fh, fh_len);
	int getattr_response = send_one(&seed);
	collect_coverage();
	printf("NFSD_GETATTR_PROBE response=%d coverage_entries=%lu\n",
		getattr_response, covered_entries);
	if (argc > 1 && !strcmp(argv[1], "--smoke"))
		return smoke(argc > 2 ? strtoul(argv[2], NULL, 10) : 100);
	if (argc > 2 && !strcmp(argv[1], "--replay"))
		return replay_directory(argv[2]);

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
	unsigned duration = argc > 1 ? strtoul(argv[1], NULL, 10) : 30;
	const char *corpus_dir = "/mnt/hostshare/nfsd-corpus";
	mkdir(corpus_dir, 0755);
	corpus[corpus_count++] = seed;
	save_sample(corpus_dir, 0, &seed);
	time_t start = time(NULL), last = start;
	while ((unsigned)(time(NULL) - start) < duration) {
		struct sample next;
		mutate(&next, &corpus[rand32() % corpus_count]);
		(void)send_one(&next);
		unsigned fresh = collect_coverage();
		executions++;
		if (fresh && corpus_count < MAX_CORPUS) {
			corpus[corpus_count] = next;
			save_sample(corpus_dir, corpus_count, &next);
			corpus_count++;
			new_pcs += fresh;
		}
		time_t now = time(NULL);
		if (now != last && now % 30 == 0) {
			printf("NFSD_FUZZ seconds=%u executions=%lu covered_entries=%lu new_pcs=%lu corpus=%u responses=%lu\n",
				(unsigned)(now - start), executions, covered_entries,
				new_pcs, corpus_count, responses);
			fflush(stdout);
			last = now;
		}
	}
	printf("NFSD_FUZZ_DONE seconds=%u executions=%lu covered_entries=%lu new_pcs=%lu corpus=%u responses=%lu\n",
		(unsigned)(time(NULL) - start), executions, covered_entries,
		new_pcs, corpus_count, responses);
	return executions && covered_entries ? 0 : 1;
}

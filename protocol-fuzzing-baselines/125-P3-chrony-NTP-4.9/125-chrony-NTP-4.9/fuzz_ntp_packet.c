/*
 * Harness for chrony 4.9's own NTP packet parser.
 *
 * Include the original translation unit so its static parse_packet() can be
 * called directly. chrony's own test/unit/ntp_core.c uses the same seam.
 */
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ntp_core.c"

static int parse_input(uint8_t const *data, size_t size)
{
	NTP_Packet packet = {0};
	NTP_PacketInfo info = {0};

	/* The upstream parser expects a fixed NTP_Packet buffer. Inputs above that
	 * protocol representation are outside this harness seam. */
	if (size > sizeof(packet)) return 2;

	memcpy(&packet, data, size);
	return parse_packet(&packet, (int)size, &info) ? 1 : 0;
}

#ifdef REPLAY_MAIN
int main(int argc, char **argv)
{
	DIR *dir;
	struct dirent *entry;
	char path[4096];
	unsigned int accepted = 0, rejected = 0, outside = 0, errors = 0;

	if (argc != 2 || !(dir = opendir(argv[1]))) {
		fprintf(stderr, "usage: %s corpus-directory\n", argv[0]);
		return 2;
	}

	while ((entry = readdir(dir))) {
		FILE *fp;
		long file_size;
		uint8_t *data;
		int result;

		if (entry->d_name[0] == '.') continue;
		if (snprintf(path, sizeof(path), "%s/%s", argv[1], entry->d_name) >= (int)sizeof(path)) {
			fprintf(stderr, "path too long\n");
			errors++;
			continue;
		}
		fp = fopen(path, "rb");
		if (!fp || fseek(fp, 0, SEEK_END) || (file_size = ftell(fp)) < 0 || fseek(fp, 0, SEEK_SET)) {
			fprintf(stderr, "%s: cannot read input\n", entry->d_name);
			if (fp) fclose(fp);
			errors++;
			continue;
		}
		data = malloc(file_size ? (size_t)file_size : 1);
		if (!data || fread(data, 1, (size_t)file_size, fp) != (size_t)file_size) {
			fprintf(stderr, "%s: read failed\n", entry->d_name);
			free(data);
			fclose(fp);
			errors++;
			continue;
		}
		fclose(fp);
		result = parse_input(data, (size_t)file_size);
		free(data);
		if (result == 1) {
			printf("%s accept\n", entry->d_name);
			accepted++;
		} else if (result == 0) {
			printf("%s reject\n", entry->d_name);
			rejected++;
		} else {
			printf("%s outside-harness-bound\n", entry->d_name);
			outside++;
		}
	}
	closedir(dir);
	printf("summary accepted=%u rejected=%u outside=%u infrastructure_errors=%u\n",
	       accepted, rejected, outside, errors);
	return errors ? 1 : 0;
}
#else
int LLVMFuzzerTestOneInput(uint8_t const *data, size_t size)
{
	(void)parse_input(data, size);
	return 0;
}
#endif

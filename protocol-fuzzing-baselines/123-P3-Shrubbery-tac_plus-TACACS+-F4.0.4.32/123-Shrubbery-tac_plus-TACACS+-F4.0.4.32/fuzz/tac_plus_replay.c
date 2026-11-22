#include "tac_plus_packet_harness.h"

#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

static int replay_file(const char *path, const char *label)
{
    FILE *f = fopen(path, "rb");
    struct stat st;
    unsigned char *data;
    size_t nread;
    int result;

    if (f == NULL || stat(path, &st) != 0 || st.st_size < 0 || st.st_size > 65536) {
        if (f != NULL)
            fclose(f);
        fprintf(stderr, "INFRA_ERROR\t%s\n", path);
        return -1;
    }
    data = malloc((size_t)st.st_size + 1);
    if (data == NULL) {
        fclose(f);
        fprintf(stderr, "INFRA_ERROR\t%s\n", path);
        return -1;
    }
    nread = fread(data, 1, (size_t)st.st_size, f);
    if (ferror(f) || nread != (size_t)st.st_size) {
        fclose(f);
        free(data);
        fprintf(stderr, "INFRA_ERROR\t%s\n", path);
        return -1;
    }
    fclose(f);

    result = tacplus_process_packet(data, nread);
    printf("%s\t%s\t%zu\n", result > 0 ? "PACKET_ACCEPTED" : result == 0 ? label : "INFRA_ERROR", path, nread);
    free(data);
    return result < 0 ? -1 : result;
}

int main(int argc, char **argv)
{
    struct stat st;
    int accepted = 0, rejected = 0, infra = 0;

    if (argc != 2) {
        fprintf(stderr, "usage: tac_plus_replay FILE_OR_DIRECTORY\n");
        return 2;
    }
    if (stat(argv[1], &st) != 0) {
        perror(argv[1]);
        return 2;
    }
    if (S_ISREG(st.st_mode)) {
        int r = replay_file(argv[1], "PACKET_REJECTED");
        return r < 0 ? 1 : 0;
    }
    if (S_ISDIR(st.st_mode)) {
        DIR *dir = opendir(argv[1]);
        struct dirent *entry;
        if (dir == NULL) {
            perror(argv[1]);
            return 2;
        }
        while ((entry = readdir(dir)) != NULL) {
            char path[4096];
            int r;
            if (entry->d_name[0] == '.')
                continue;
            if (snprintf(path, sizeof(path), "%s/%s", argv[1], entry->d_name) >= (int)sizeof(path)) {
                infra++;
                continue;
            }
            r = replay_file(path, "PACKET_REJECTED");
            if (r > 0)
                accepted++;
            else if (r == 0)
                rejected++;
            else
                infra++;
        }
        closedir(dir);
    }
    printf("replayed=%d packet_accepted=%d packet_rejected=%d infrastructure_errors=%d\n", accepted + rejected + infra, accepted, rejected, infra);
    return infra == 0 ? 0 : 1;
}

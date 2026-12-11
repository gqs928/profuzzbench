#include "chrony_ntp_packet_harness.h"

#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

static int replay_file(const char *path, unsigned long *accepted,
                       unsigned long *rejected, unsigned long *outside,
                       unsigned long *infra)
{
    FILE *f = fopen(path, "rb");
    struct stat st;
    uint8_t *data;
    size_t read_count;
    NTP_PacketInfo info;
    int result;

    if (f == NULL || stat(path, &st) != 0 || st.st_size < 0) {
        if (f != NULL)
            fclose(f);
        fprintf(stderr, "INFRA_ERROR\t%s\n", path);
        (*infra)++;
        return -1;
    }
    data = malloc((size_t)st.st_size + 1);
    if (data == NULL) {
        fclose(f);
        fprintf(stderr, "INFRA_ERROR\t%s\n", path);
        (*infra)++;
        return -1;
    }
    read_count = fread(data, 1, (size_t)st.st_size, f);
    if (ferror(f) || read_count != (size_t)st.st_size) {
        fclose(f);
        free(data);
        fprintf(stderr, "INFRA_ERROR\t%s\n", path);
        (*infra)++;
        return -1;
    }
    fclose(f);

    result = chrony_parse_ntp_packet(data, read_count, &info);
    if (result > 0) {
        (*accepted)++;
        printf("NTP_PACKET_ACCEPTED\t%s\t%zu\tversion=%d\tmode=%d\text_fields=%d\tauth=%d\n",
               path, read_count, info.version, info.mode, info.ext_fields,
               info.auth.mode);
    } else if (result == 0) {
        (*rejected)++;
        printf("NTP_PACKET_REJECTED\t%s\t%zu\tversion=%d\tmode=%d\text_fields=%d\tauth=%d\n",
               path, read_count, info.version, info.mode, info.ext_fields,
               info.auth.mode);
    } else {
        (*outside)++;
        printf("OUTSIDE_TARGET_SEAM\t%s\t%zu\n", path, read_count);
    }
    free(data);
    return 0;
}

int main(int argc, char **argv)
{
    struct stat st;
    unsigned long accepted = 0, rejected = 0, outside = 0, infra = 0;

    if (argc != 2) {
        fprintf(stderr, "usage: chrony_ntp_packet_replay FILE_OR_DIRECTORY\n");
        return 2;
    }
    if (stat(argv[1], &st) != 0) {
        perror(argv[1]);
        return 2;
    }
    if (S_ISREG(st.st_mode)) {
        return replay_file(argv[1], &accepted, &rejected, &outside, &infra) == 0 ? 0 : 1;
    }
    if (!S_ISDIR(st.st_mode)) {
        fprintf(stderr, "not a regular file or directory: %s\n", argv[1]);
        return 2;
    }

    DIR *dir = opendir(argv[1]);
    struct dirent *entry;
    if (dir == NULL) {
        perror(argv[1]);
        return 2;
    }
    while ((entry = readdir(dir)) != NULL) {
        char path[4096];
        if (entry->d_name[0] == '.')
            continue;
        if (snprintf(path, sizeof(path), "%s/%s", argv[1], entry->d_name) >=
                (int)sizeof(path) ||
            replay_file(path, &accepted, &rejected, &outside, &infra) != 0)
            infra++;
    }
    closedir(dir);
    printf("accepted=%lu rejected=%lu outside_target_seam=%lu infrastructure_errors=%lu\n",
           accepted, rejected, outside, infra);
    return infra == 0 ? 0 : 1;
}

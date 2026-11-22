#include <freeDiameter/freeDiameter-host.h>
#include <freeDiameter/libfdproto.h>

#include <dirent.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

int fd_bench_parse_stream(const uint8_t *data, size_t size);

int main(int argc, char **argv) {
    DIR *dir;
    struct dirent *entry;
    size_t replayed = 0;
    if (argc != 2) {
        fprintf(stderr, "usage: replay_corpus DIRECTORY\n");
        return 2;
    }
    if (fd_libproto_init() != 0) {
        fprintf(stderr, "fd_libproto_init failed\n");
        return 2;
    }
    dir = opendir(argv[1]);
    if (dir == NULL) {
        perror("opendir");
        return 2;
    }
    while ((entry = readdir(dir)) != NULL) {
        char path[4096];
        struct stat st;
        FILE *file;
        uint8_t *data;
        size_t size;
        if (entry->d_name[0] == '.') continue;
        if (snprintf(path, sizeof(path), "%s/%s", argv[1], entry->d_name) >= (int)sizeof(path)) {
            fprintf(stderr, "path too long\n");
            closedir(dir);
            return 2;
        }
        if (stat(path, &st) != 0 || !S_ISREG(st.st_mode) || st.st_size < 0 || st.st_size > 65535) continue;
        file = fopen(path, "rb");
        if (file == NULL) {
            perror(path);
            closedir(dir);
            return 2;
        }
        size = (size_t)st.st_size;
        data = (uint8_t *)malloc(size == 0 ? 1 : size);
        if (data == NULL || fread(data, 1, size, file) != size || ferror(file)) {
            fprintf(stderr, "failed to read %s\n", path);
            free(data);
            fclose(file);
            closedir(dir);
            return 2;
        }
        fclose(file);
        (void)fd_bench_parse_stream(data, size);
        printf("%s\t%zu\tINVOKED\n", entry->d_name, size);
        free(data);
        replayed++;
    }
    closedir(dir);
    fd_libproto_fini();
    printf("replayed=%zu\n", replayed);
    return 0;
}

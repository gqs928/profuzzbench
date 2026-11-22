#include <dirent.h>
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

int snmp_bench_parse_one(const uint8_t *data, size_t size);

int main(int argc, char **argv) {
    DIR *dir;
    struct dirent *entry;
    size_t replayed = 0;
    size_t accepted = 0;
    size_t rejected = 0;
    const char *path;

    if (argc != 2) {
        fprintf(stderr, "usage: replay_corpus DIRECTORY\n");
        return 2;
    }
    path = argv[1];
    dir = opendir(path);
    if (dir == NULL) {
        perror("opendir");
        return 2;
    }

    while ((entry = readdir(dir)) != NULL) {
        char full_path[4096];
        struct stat st;
        FILE *file;
        uint8_t *data;
        size_t size;
        size_t read_size;
        int result;

        if (entry->d_name[0] == '.') {
            continue;
        }
        if (snprintf(full_path, sizeof(full_path), "%s/%s", path, entry->d_name) >= (int)sizeof(full_path)) {
            fprintf(stderr, "path too long: %s\n", entry->d_name);
            closedir(dir);
            return 2;
        }
        if (stat(full_path, &st) != 0 || !S_ISREG(st.st_mode) || st.st_size < 0 || st.st_size > 65535) {
            continue;
        }
        file = fopen(full_path, "rb");
        if (file == NULL) {
            perror(full_path);
            closedir(dir);
            return 2;
        }
        size = (size_t)st.st_size;
        data = (uint8_t *)malloc(size == 0 ? 1 : size);
        if (data == NULL) {
            fclose(file);
            closedir(dir);
            return 2;
        }
        read_size = fread(data, 1, size, file);
        if (read_size != size || ferror(file)) {
            fprintf(stderr, "short read: %s\n", full_path);
            free(data);
            fclose(file);
            closedir(dir);
            return 2;
        }
        fclose(file);

        result = snmp_bench_parse_one(data, size);
        printf("%s\t%zu\t%s\t%d\n", entry->d_name, size, result == 0 ? "ACCEPT" : "REJECT", result);
        if (result == 0) {
            accepted++;
        } else {
            rejected++;
        }
        replayed++;
        free(data);
    }
    closedir(dir);
    printf("replayed=%zu accepted=%zu rejected=%zu\n", replayed, accepted, rejected);
    return 0;
}

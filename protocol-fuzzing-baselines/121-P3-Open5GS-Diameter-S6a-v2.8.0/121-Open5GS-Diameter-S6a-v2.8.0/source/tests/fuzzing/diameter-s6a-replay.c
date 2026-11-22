#include <dirent.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

int LLVMFuzzerInitialize(int *argc, char ***argv);
int open5gs_diam_parse_one(const uint8_t *data, size_t size);

int main(int argc, char **argv)
{
    DIR *dir;
    struct dirent *entry;
    size_t total = 0, framing_rejected = 0, dictionary_rejected = 0, accepted = 0;
    if (argc != 2) {
        fprintf(stderr, "usage: diameter-s6a-replay DIRECTORY\n");
        return 2;
    }
    if (LLVMFuzzerInitialize(&argc, &argv) != 0) return 2;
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
        int result;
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
        data = malloc(size == 0 ? 1 : size);
        if (data == NULL || fread(data, 1, size, file) != size || ferror(file)) {
            fprintf(stderr, "failed to read %s\n", path);
            free(data);
            fclose(file);
            closedir(dir);
            return 2;
        }
        fclose(file);
        result = open5gs_diam_parse_one(data, size);
        printf("%s\t%zu\t%s\n", entry->d_name, size,
                result < 0 ? "FRAME_REJECTED" : result == 0 ? "S6A_DICTIONARY_ACCEPTED" : "S6A_DICTIONARY_REJECTED");
        framing_rejected += result < 0;
        accepted += result == 0;
        dictionary_rejected += result > 0;
        total++;
        free(data);
    }
    closedir(dir);
    printf("replayed=%zu framing_rejected=%zu dictionary_accepted=%zu dictionary_rejected=%zu\n",
            total, framing_rejected, accepted, dictionary_rejected);
    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "my-zip: file1 [file2 ...]\n");
        return 1;
    }

    uint32_t count = 0;
    int prev = -1;

    for (int i = 1; i < argc; i++) {
        FILE *fp = fopen(argv[i], "r");
        if (fp == NULL) {
            fprintf(stderr, "my-zip: cannot open file\n");
            return 1;
        }

        int c;
        while ((c = fgetc(fp)) != EOF) {
            if (prev == -1) {
                prev = c;
                count = 1;
            } else if (c == prev) {
                count++;
            } else {
                fwrite(&count, sizeof(uint32_t), 1, stdout);
                char ch = (char)prev;
                fwrite(&ch, sizeof(char), 1, stdout);
                prev = c;
                count = 1;
            }
        }

        fclose(fp);
    }

    if (prev != -1) {
        fwrite(&count, sizeof(uint32_t), 1, stdout);
        char ch = (char)prev;
        fwrite(&ch, sizeof(char), 1, stdout);
    }

    return 0;
}

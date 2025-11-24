#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void grep_stream(FILE *fp, const char *searchterm) {
    char *line = NULL;
    size_t len = 0;
    ssize_t nread;

    while ((nread = getline(&line, &len, fp)) != -1) {
        (void)nread;
        if (searchterm[0] == '\0' || strstr(line, searchterm) != NULL) {
            fputs(line, stdout);
        }
    }

    free(line);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "my-grep: searchterm [file ...]\n");
        return 1;
    }

    const char *searchterm = argv[1];

    if (argc == 2) {
        grep_stream(stdin, searchterm);
        return 0;
    }

    for (int i = 2; i < argc; i++) {
        FILE *fp = fopen(argv[i], "r");
        if (fp == NULL) {
            fprintf(stderr, "my-grep: cannot open file\n");
            return 1;
        }
        grep_stream(fp, searchterm);
        fclose(fp);
    }

    return 0;
}

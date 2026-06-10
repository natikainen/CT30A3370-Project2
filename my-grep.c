#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Read 'fp' line by line and print every line containing 'term'. */
static void grep_stream(const char *term, FILE *fp) {
    char   *line = NULL;
    size_t  cap  = 0;
    ssize_t len;

    while ((len = getline(&line, &cap, fp)) != -1) {
        if (strstr(line, term) != NULL) {
            printf("%s", line);
        }
    }
    free(line);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("my-grep: searchterm [file ...]\n");
        exit(1);
    }

    const char *term = argv[1];

    /* No files: search standard input. */
    if (argc == 2) {
        grep_stream(term, stdin);
        return 0;
    }

    /* Otherwise search each named file in turn. */
    for (int i = 2; i < argc; i++) {
        FILE *fp = fopen(argv[i], "r");
        if (!fp) {
            printf("my-grep: cannot open file\n");
            exit(1);
        }
        grep_stream(term, fp);
        fclose(fp);
    }

    return 0;
}

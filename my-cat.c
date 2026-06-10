#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    /* No files given: nothing to do. */
    if (argc == 1) {
        return 0;
    }

    /* Copy each file to stdout in 4 KB chunks. */
    for (int i = 1; i < argc; i++) {
        FILE *fp = fopen(argv[i], "r");
        if (!fp) {
            printf("my-cat: cannot open file\n");
            exit(1);
        }

        char buf[4096];
        size_t n;
        while ((n = fread(buf, 1, sizeof(buf), fp)) > 0) {
            fwrite(buf, 1, n, stdout);
        }

        fclose(fp);
    }

    return 0;
}

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("my-unzip: file1 [file2 ...]\n");
        exit(1);
    }

    for (int i = 1; i < argc; i++) {
        FILE *fp = fopen(argv[i], "rb");
        if (!fp) {
            printf("my-unzip: cannot open file\n");
            exit(1);
        }

        int  count;
        char ch;

        /* Read (count, char) pairs until the stream ends; loop stops as soon
         * as either field cannot be fully read, so trailing junk is ignored. */
        while (fread(&count, sizeof(int), 1, fp) == 1 &&
               fread(&ch,    sizeof(char), 1, fp) == 1) {
            for (int j = 0; j < count; j++) {
                putchar(ch);
            }
        }

        fclose(fp);
    }

    return 0;
}

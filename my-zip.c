#include <stdio.h>
#include <stdlib.h>

/* Emit one RLE record: 4-byte count followed by the run's character. */
static void write_run(int count, char ch) {
    fwrite(&count, sizeof(int), 1, stdout);
    fwrite(&ch,    sizeof(char), 1, stdout);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("my-zip: file1 [file2 ...]\n");
        exit(1);
    }

    int  run_count = 0;   /* length of the run currently being built */
    char run_char  = 0;   /* the character that run consists of */

    for (int i = 1; i < argc; i++) {
        FILE *fp = fopen(argv[i], "r");
        if (!fp) {
            printf("my-zip: cannot open file\n");
            exit(1);
        }

        int c;
        while ((c = fgetc(fp)) != EOF) {
            char ch = (char)c;
            if (run_count == 0) {
                /* Start the very first run. */
                run_char  = ch;
                run_count = 1;
            } else if (ch == run_char) {
                /* Same char as current run: just extend it. */
                run_count++;
            } else {
                /* Run ended: flush it and start a new run on this char. */
                write_run(run_count, run_char);
                run_char  = ch;
                run_count = 1;
            }
        }

        fclose(fp);
    }

    /* Flush the final pending run (if any input was read). */
    if (run_count > 0) {
        write_run(run_count, run_char);
    }

    return 0;
}

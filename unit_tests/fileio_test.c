#include <stdio.h>
#include "fileio.h"

int main(int argc, char **argv)
{
    Buffer b;
    FileStatus st;

    if (argc != 3) {
        fprintf(stderr, "usage: %s in out\n", argv[0]);
        return 1;
    }
    st = file_load(&b, argv[1]);
    if (st != FILE_OK && st != FILE_NEW) {
        fprintf(stderr, "load failed (%d)\n", st);
        return 1;
    }
    printf("loaded %zu lines (status %d)\n", b.count, st);
    if (file_save(&b, argv[2]) != FILE_OK) {
        fprintf(stderr, "save failed\n");
        buffer_free(&b);
        return 1;
    }
    buffer_free(&b);
    return 0;
}
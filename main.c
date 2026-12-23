#include <stdio.h>
#include "editor_loop.h"

int main(int argc, char **argv) {
    Editor ed;

    if(argc < 2){
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    if (editor_init(&ed, argv[1]) != 0)
        return 1;
    editor_run(&ed);
    editor_free(&ed);
    return 0;
}
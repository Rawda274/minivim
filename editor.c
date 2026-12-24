#include <stdio.h>
#include <string.h>
#include "editor_loop.h"
#include "display.h"
#include "normal.h"
#include "fileio.h"
#include "vim_io.h"
#include "insert_mode.h"

int editor_init(Editor *ed, const char *filename) {
    FileStatus st;

    memset(ed, 0, sizeof *ed);
    if (strlen(filename) >= sizeof ed->filename) {
        fprintf(stderr, "File name is too long.\n");
        return -1;
    }
    snprintf(ed->filename, sizeof ed->filename, "%s", filename);

    st = file_load(&ed->buf, ed->filename);
    if (st != FILE_OK && st != FILE_NEW) {
        fprintf(stderr, "Cannot open '%s'.\n", ed->filename);
        return -1;
    }
    if (undo_init(&ed->undo) != 0) {
        buffer_free(&ed->buf);
        return -1;
    }
    ed->mode = MODE_NORMAL;
    ed->running = 1;
    return 0;
}

void editor_free(Editor *ed) {
    undo_free(&ed->undo);
    buffer_free(&ed->buf);
}

void editor_run(Editor *ed) {
    while (ed->running) {
        int key;

        display_refresh(ed);
        key = read_key();
        if (key == VIM_KEY_EOF)
            break;
        if (ed->mode == MODE_INSERT)
            insert_mode_handle_key(ed, key);
        else if (key == 'q')     /* TEMPORARY exit, removed later */
            ed->running = 0;
        else
            normal_handle_key(ed, key);
    }
}
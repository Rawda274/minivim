#include <stdio.h>
#include "insert_mode.h"
#include "insert.h"
#include "vim_io.h"

void insert_mode_enter(Editor *ed, int after) {
    size_t col = ed->col;

    if (after && ed->buf.lines[ed->row].length > 0)
        col++;
    if (undo_begin(&ed->undo, &ed->buf, ed->row, col, ed->modified) != 0) {
        snprintf(ed->msg, sizeof ed->msg, "Out of memory");
        return;
    }
    ed->col = col;
    ed->mode = MODE_INSERT;
    ed->msg[0] = '\0';
}

static void leave_insert(Editor *ed) {
    insert_leave(&ed->col);
    ed->want_col = ed->col;
    ed->mode = MODE_NORMAL;
    undo_end(&ed->undo, &ed->buf);
}

void insert_mode_handle_key(Editor *ed, int key) {
    int rc = 0;

    if (key == VIM_KEY_ESC) {
        leave_insert(ed);
        return;
    }
    if (key == VIM_KEY_ENTER)
        rc = insert_newline(&ed->buf, &ed->row, &ed->col);
    else if (key == VIM_KEY_BACKSPACE && ed->row == 0 && ed->col == 0)
        return;                      /* nothing before the cursor */
    else if (key == VIM_KEY_BACKSPACE)
        rc = insert_backspace(&ed->buf, &ed->row, &ed->col);
    else if (key >= 32 && key <= 126)
        rc = insert_char(&ed->buf, &ed->row, &ed->col, key);
    else
        return;
    if (rc != 0) {
        snprintf(ed->msg, sizeof ed->msg, "Out of memory");
        return;
    }
    ed->modified = 1;
}


void insert_mode_open_line(Editor *ed, int below) {
    size_t at = below ? ed->row + 1 : ed->row;

    if (undo_begin(&ed->undo, &ed->buf, ed->row, ed->col, ed->modified) != 0) {
        snprintf(ed->msg, sizeof ed->msg, "Out of memory");
        return;
    }
    if (buffer_insert_line(&ed->buf, at) != 0) {
        snprintf(ed->msg, sizeof ed->msg, "Out of memory");
        undo_end(&ed->undo, &ed->buf);
        return;
    }
    ed->row = at;
    ed->col = 0;
    ed->want_col = 0;
    ed->mode = MODE_INSERT;
    ed->modified = 1;
    ed->msg[0] = '\0';
}
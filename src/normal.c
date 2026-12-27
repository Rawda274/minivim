#include <stdio.h>
#include "insert_mode.h"
#include "normal.h"
#include "buffer.h"
#include "undo.h"
#include "vim_io.h"
#include "command.h"
#include "display.h"
#include "motion.h"
#include "search.h"

static size_t line_length(const Editor *ed, size_t row) {
    return row < ed->buf.count ? ed->buf.lines[row].length : 0;
}

static size_t max_col(size_t len) {
    return len > 0 ? len - 1 : 0;
}

static void move_left(Editor *ed) {
    if (ed->col > 0) {
        ed->col--;
        ed->want_col = ed->col;
    }
}

static void move_right(Editor *ed) {
    if (ed->col < max_col(line_length(ed, ed->row))) {
        ed->col++;
        ed->want_col = ed->col;
    }
}

static void move_to_row(Editor *ed, size_t new_row) {
    size_t limit = max_col(line_length(ed, new_row));

    ed->row = new_row;
    ed->col = ed->want_col < limit ? ed->want_col : limit;
}

static void move_down(Editor *ed) {
    if (ed->row + 1 < ed->buf.count)
        move_to_row(ed, ed->row + 1);
}

static void move_up(Editor *ed) {
    if (ed->row > 0)
        move_to_row(ed, ed->row - 1);
}


static void delete_char(Editor *ed) {
    Line *line = &ed->buf.lines[ed->row];

    if (line->length == 0)
        return;                      /* empty line: nothing to delete */
    if (undo_begin(&ed->undo, &ed->buf, ed->row, ed->col, ed->modified) != 0) {
        snprintf(ed->msg, sizeof ed->msg, "Out of memory");
        return;
    }
    line_delete_char(line, ed->col);
    ed->modified = 1;
    if (ed->col > max_col(line->length))
        ed->col = max_col(line->length);   /* deleted the last char */
    ed->want_col = ed->col;
    undo_end(&ed->undo, &ed->buf);
}

static void delete_line(Editor *ed) {
    /* like Vim: undo returns no further right than the first non-blank */
    size_t back = 0;

    while (back < ed->col && ed->buf.lines[ed->row].text[back] == ' ')
        back++;
    if (undo_begin(&ed->undo, &ed->buf, ed->row, back, ed->modified) != 0) {
        snprintf(ed->msg, sizeof ed->msg, "Out of memory");
        return;
    }
    if (ed->buf.count == 1) {
        /* the only line: keep one empty line (Vim does the same) */
        ed->buf.lines[0].length = 0;
        ed->buf.lines[0].text[0] = '\0';
    } else {
        buffer_delete_line(&ed->buf, ed->row);
        if (ed->row >= ed->buf.count)
            ed->row = ed->buf.count - 1;   /* deleted the last line */
    }
        /* like Vim: go to the first non-blank character of the line */
    size_t len = line_length(ed, ed->row);
    size_t col = 0;

    while (col < len && ed->buf.lines[ed->row].text[col] == ' ')
        col++;
    ed->col = col < len ? col : max_col(len);
    ed->want_col = ed->col;
    ed->modified = 1;
    undo_end(&ed->undo, &ed->buf);
}

/* shared by undo and redo: show the result and remember the column */
static void show_history_result(Editor *ed, int rc, const char *limit_msg) {
    if (rc == 0)
        ed->msg[0] = '\0';
    else if (rc == 1)
        snprintf(ed->msg, sizeof ed->msg, "%s", limit_msg);
    else if (rc < 0)
        snprintf(ed->msg, sizeof ed->msg, "Out of memory");
    ed->want_col = ed->col;
}

static void do_undo(Editor *ed) {
    int rc = undo_undo(&ed->undo, &ed->buf,
                       &ed->row, &ed->col, &ed->modified);

    show_history_result(ed, rc, "Already at oldest change");
}

static void do_redo(Editor *ed) {
    int rc = undo_redo(&ed->undo, &ed->buf,
                       &ed->row, &ed->col, &ed->modified);

    show_history_result(ed, rc, "Already at newest change");
}

static void run_command(Editor *ed) {
    char line[128];
    CommandResult res;

    ed->mode = MODE_COMMAND;
    display_refresh(ed);
    move_cursor(SCREEN_ROWS, 1);
    printf("\033[2K:");
    fflush(stdout);
    if (vim_read_line(line, sizeof line) != 0) {
        ed->running = 0;                 /* input ended */
        return;
    }
    ed->msg[0] = '\0';
    res = command_execute(line, &ed->buf, ed->filename,
                          &ed->modified, ed->msg, sizeof ed->msg);
    if (res == CMD_QUIT)
        ed->running = 0;
    else if (ed->modified == 0)
        undo_mark_saved(&ed->undo);
    ed->mode = MODE_NORMAL;
}


void normal_handle_key(Editor *ed, int key) {
    static int pending = 0;          /* 'd' waiting for its second key */

    if (pending == 'd') {
        pending = 0;
        if (key == 'd')
            delete_line(ed);
        return;                      /* any other key cancels the d */
    }

    if (motion_handle_key(ed, key) || search_handle_key(ed, key))
        return;

        
    switch (key) {
    case 'h': move_left(ed);    break;
    case 'l': move_right(ed);   break;
    case 'j': move_down(ed);    break;
    case 'k': move_up(ed);      break;
    case 'x': delete_char(ed);  break;
    case 'd': pending = 'd';    break;
    case 'i': insert_mode_enter(ed, 0); break;
    case 'a': insert_mode_enter(ed, 1); break;
    case 'u': do_undo(ed); break;
    case VIM_KEY_CTRL_R: do_redo(ed); break;
    case ':': run_command(ed); break;
    case 'o': insert_mode_open_line(ed, 1); break;
    case 'O': insert_mode_open_line(ed, 0); break;
    default:  break;
    }
}

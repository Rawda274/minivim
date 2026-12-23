#include <stdio.h>
#include "normal.h"

static size_t line_length(const Editor *ed, size_t row) {
    return row < ed->buf.count ? ed->buf.lines[row].length : 0;
}

static size_t max_col(size_t len) {
    return len > 0 ? len - 1 : 0;
}

static void move_left(Editor *ed) {
    if (ed->col > 0)
        ed->col--;
    ed->want_col = ed->col;
}

static void move_right(Editor *ed) {
    if (ed->col < max_col(line_length(ed, ed->row)))
        ed->col++;
    ed->want_col = ed->col;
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

void normal_handle_key(Editor *ed, int key) {
    switch (key) {
    case 'h': move_left(ed);  break;
    case 'l': move_right(ed); break;
    case 'j': move_down(ed);  break;
    case 'k': move_up(ed);    break;
    case 'x': delete_char(ed); break;
    default:  break;
    }
}
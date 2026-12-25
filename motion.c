#include <ctype.h>
#include "motion.h"

static size_t line_len(const Editor *ed, size_t row)
{
    return ed->buf.lines[row].length;
}

static int char_type(const Editor *ed, size_t row, size_t col)
{
    unsigned char c;

    if (col >= line_len(ed, row)) {
        return 0;
    }
    c = (unsigned char)ed->buf.lines[row].text[col];
    if (c == ' ' || c == '\t') {
        return 0;
    }
    if (isalnum(c) || c == '_') {
        return 2;
    }
    return 1;
}

static int step_forward(const Editor *ed, size_t *row, size_t *col)
{
    if (*col < line_len(ed, *row)) {
        (*col)++;
        return 1;
    }
    if (*row + 1 < ed->buf.count) {
        (*row)++;
        *col = 0;
        return 1;
    }
    return 0;
}

static int step_back(const Editor *ed, size_t *row, size_t *col)
{
    if (*col > 0) {
        (*col)--;
        return 1;
    }
    if (*row > 0) {
        (*row)--;
        *col = line_len(ed, *row);
        return 1;
    }
    return 0;
}

static void go_to(Editor *ed, size_t row, size_t col)
{
    size_t len = line_len(ed, row);

    if (len == 0) {
        col = 0;
    } else if (col >= len) {
        col = len - 1;
    }
    ed->row = row;
    ed->col = col;
    ed->want_col = col;
}

static void go_to_line(Editor *ed, size_t row)
{
    size_t col = 0;

    while (col < line_len(ed, row) && char_type(ed, row, col) == 0) {
        col++;
    }
    go_to(ed, row, col);
}

static void line_end(Editor *ed)
{
    go_to(ed, ed->row, line_len(ed, ed->row));
    ed->want_col = (size_t)-1;
}

static void next_word(Editor *ed)
{
    size_t row = ed->row;
    size_t col = ed->col;
    int type = char_type(ed, row, col);

    while (type != 0 && char_type(ed, row, col) == type) {
        step_forward(ed, &row, &col);
    }
    while (char_type(ed, row, col) == 0) {
        if (row != ed->row && line_len(ed, row) == 0) {
            break;
        }
        if (step_forward(ed, &row, &col) == 0) {
            break;
        }
    }
    go_to(ed, row, col);
}

static void previous_word(Editor *ed)
{
    size_t row = ed->row;
    size_t col = ed->col;
    int type;

    if (step_back(ed, &row, &col) == 0) {
        return;
    }
    while (char_type(ed, row, col) == 0) {
        if (row != ed->row && line_len(ed, row) == 0) {
            break;
        }
        if (step_back(ed, &row, &col) == 0) {
            break;
        }
    }
    type = char_type(ed, row, col);
    while (type != 0 && col > 0 && char_type(ed, row, col - 1) == type) {
        col--;
    }
    go_to(ed, row, col);
}

int motion_handle_key(Editor *ed, int key)
{
    static int waiting_g = 0;

    if (waiting_g) {
        waiting_g = 0;
        if (key == 'g') {
            go_to_line(ed, 0);
        }
        return 1;
    }
    switch (key) {
    case '0': go_to(ed, ed->row, 0);            return 1;
    case '$': line_end(ed);                     return 1;
    case 'G': go_to_line(ed, ed->buf.count - 1); return 1;
    case 'g': waiting_g = 1;                    return 1;
    case 'w': next_word(ed);                    return 1;
    case 'b': previous_word(ed);                return 1;
    default:                                    return 0;
    }
}

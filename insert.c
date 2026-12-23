#include "insert.h"

int insert_char(Buffer *b, size_t *row, size_t *col, int key)
{
    if (key < 32 || key > 126)
        return 0;
    if (*row >= b->count || *col > b->lines[*row].length)
        return -1;
    if (line_insert_char(&b->lines[*row], *col, (char)key) != 0)
        return -1;
    (*col)++;
    return 0;
}

int insert_newline(Buffer *b, size_t *row, size_t *col)
{
    if (buffer_split_line(b, *row, *col) != 0)
        return -1;
    (*row)++;
    *col = 0;
    return 0;
}

int insert_backspace(Buffer *b, size_t *row, size_t *col)
{
    size_t prev_len;

    if (*row >= b->count || *col > b->lines[*row].length)
        return -1;
    if (*col > 0) {
        if (line_delete_char(&b->lines[*row], *col - 1) != 0)
            return -1;
        (*col)--;
        return 0;
    }
    if (*row == 0)
        return 0;
    prev_len = b->lines[*row - 1].length;
    if (buffer_join_with_next(b, *row - 1) != 0)
        return -1;
    (*row)--;
    *col = prev_len;
    return 0;
}

void insert_leave(size_t *col)
{
    if (*col > 0)
        (*col)--;
}
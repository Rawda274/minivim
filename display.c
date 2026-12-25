#include <stdio.h>
#include "display.h"
#include "vim_io.h"

static const char *mode_name(Mode m) {
    switch (m) {
    case MODE_NORMAL:  return "NORMAL";
    case MODE_INSERT:  return "INSERT";
    case MODE_COMMAND: return "COMMAND";
    }
    return "?";
}

static void scroll_to_cursor(Editor *ed) {
    if (ed->row < ed->top_row)
        ed->top_row = ed->row;
    if (ed->row >= ed->top_row + TEXT_ROWS)
        ed->top_row = ed->row - TEXT_ROWS + 1;
    if (ed->col < ed->left_col)
        ed->left_col = ed->col;
    if (ed->col >= ed->left_col + SCREEN_COLS)
        ed->left_col = ed->col - SCREEN_COLS + 1;
}


static void draw_row(const Editor *ed, size_t file_row) {
    const Line *line;
    size_t i, n;

    if (file_row >= ed->buf.count) {
        putchar('~');
        return;
    }
    line = &ed->buf.lines[file_row];
        line = &ed->buf.lines[file_row];
    if (line->length <= ed->left_col)
        return;
    n = line->length - ed->left_col;
    if (n > SCREEN_COLS)
        n = SCREEN_COLS;
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)line->text[ed->left_col + i];
        putchar(c >= 32 && c < 127 ? c : '?');
    }
}

static void draw_status_bar(const Editor *ed) {
    char bar[512];
    snprintf(bar, sizeof bar, " %s | %s%s | %zu:%zu | %s",
             mode_name(ed->mode), ed->filename,
             ed->modified ? " [+]" : "",
             ed->row + 1, ed->col + 1, ed->msg);
    printf("\033[7m%-*.*s\033[0m", SCREEN_COLS, SCREEN_COLS, bar);
}

void display_refresh(Editor *ed) {
    size_t i;

    scroll_to_cursor(ed);
    clear_screen();
    for (i = 0; i < TEXT_ROWS; i++) {
        draw_row(ed, ed->top_row + i);
        putchar('\n');
    }
    draw_status_bar(ed);
    move_cursor((int)(ed->row - ed->top_row) + 1,
                (int)(ed->col - ed->left_col) + 1);
    fflush(stdout);
}
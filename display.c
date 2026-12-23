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

static void draw_row(const Editor *ed, size_t file_row) {
    const Line *line;
    size_t i, n;

    if (file_row >= ed->buf.count) {
        putchar('~');
        return;
    }
    line = &ed->buf.lines[file_row];
    n = line->length;
    if (n > SCREEN_COLS)
        n = SCREEN_COLS;
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)line->text[i];
        putchar(c >= 32 && c < 127 ? c : '?');
    }
}

static void draw_status_bar(const Editor *ed) {
    char bar[512];
    snprintf(bar, sizeof bar, " %s | %s | %zu:%zu | %s",
             mode_name(ed->mode), ed->filename,
             ed->row + 1, ed->col + 1, ed->msg);
    printf("\033[7m%-*.*s\033[0m", SCREEN_COLS, SCREEN_COLS, bar);
}

void display_refresh(Editor *ed) {
    size_t i;

    clear_screen();
    for (i = 0; i < TEXT_ROWS; i++) {
        draw_row(ed, i);
        putchar('\n');
    }
    draw_status_bar(ed);
    move_cursor((int)ed->row + 1, (int)ed->col + 1);
    fflush(stdout);
}
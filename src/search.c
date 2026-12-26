#include <stdio.h>
#include <string.h>
#include "search.h"
#include "display.h"
#include "vim_io.h"

#define PATTERN_SIZE 100

static char pattern[PATTERN_SIZE] = "";

static void find_next(Editor *ed)
{
    size_t i;

    for (i = 0; i <= ed->buf.count; i++) {
        size_t row = (ed->row + i) % ed->buf.count;
        size_t start = 0;
        const char *text = ed->buf.lines[row].text;
        const char *found;

        if (i == 0) {
            start = ed->col + 1;
        }
        if (start >= ed->buf.lines[row].length) {
            continue;
        }
        found = strstr(text + start, pattern);
        if (found != NULL) {
            if (ed->row + i >= ed->buf.count) {
                snprintf(ed->msg, sizeof ed->msg,
                         "search hit BOTTOM, continuing at TOP");
            } else {
                ed->msg[0] = '\0';
            }
            ed->row = row;
            ed->col = (size_t)(found - text);
            ed->want_col = ed->col;
            return;
        }
    }
    snprintf(ed->msg, sizeof ed->msg, "Pattern not found: %s", pattern);
}

static void ask_pattern(Editor *ed)
{
    char input[PATTERN_SIZE];

    ed->mode = MODE_COMMAND;
    display_refresh(ed);
    move_cursor(SCREEN_ROWS, 1);
    printf("\033[2K/");
    fflush(stdout);
    if (vim_read_line(input, sizeof input) != 0) {
        ed->running = 0;
        return;
    }
    ed->mode = MODE_NORMAL;
    if (input[0] != '\0') {
        strcpy(pattern, input);
    }
}

int search_handle_key(Editor *ed, int key)
{
    if (key != '/' && key != 'n') {
        return 0;
    }
    if (key == '/') {
        ask_pattern(ed);
    }
    if (ed->running == 0) {
        return 1;
    }
    if (pattern[0] == '\0') {
        snprintf(ed->msg, sizeof ed->msg, "No previous search");
    } else {
        find_next(ed);
    }
    return 1;
}

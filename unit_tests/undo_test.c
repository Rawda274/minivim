#include <stdio.h>
#include <string.h>
#include "buffer.h"
#include "undo.h"

static int failures = 0;

static void check(const char *what, int ok)
{
    printf("%-34s %s\n", what, ok ? "OK" : "FAIL");
    if (!ok)
        failures++;
}

static void add_char(UndoHistory *h, Buffer *b, int *modified, char c)
{
    undo_begin(h, b, 0, 0, *modified);
    line_insert_char(&b->lines[0], 0, c);
    *modified = 1;
    undo_end(h, b);
}

int main(void)
{
    Buffer b;
    UndoHistory h;
    size_t row = 0, col = 0;
    int modified = 0;
    int i, steps;

    if (buffer_init(&b) != 0 || undo_init(&h) != 0)
        return 1;

    check("undo on empty history", undo_undo(&h, &b, &row, &col, &modified) == 1);
    check("redo on empty history", undo_redo(&h, &b, &row, &col, &modified) == 1);

    add_char(&h, &b, &modified, 'a');
    add_char(&h, &b, &modified, 'b');
    check("two changes", strcmp(b.lines[0].text, "ba") == 0);

    undo_undo(&h, &b, &row, &col, &modified);
    check("undo once", strcmp(b.lines[0].text, "a") == 0 && modified == 1);
    undo_undo(&h, &b, &row, &col, &modified);
    check("undo twice, not modified", b.lines[0].length == 0 && modified == 0);
    undo_redo(&h, &b, &row, &col, &modified);
    check("redo", strcmp(b.lines[0].text, "a") == 0 && modified == 1);

    undo_begin(&h, &b, 0, 0, modified);
    check("no change: step discarded", undo_end(&h, &b) == 0);
    check("no change: redo is kept", h.redo_count == 1);

    add_char(&h, &b, &modified, 'c');
    check("new change clears redo", undo_redo(&h, &b, &row, &col, &modified) == 1);

    modified = 0;
    undo_mark_saved(&h);
    undo_undo(&h, &b, &row, &col, &modified);
    check("undo after save is modified", modified == 1);
    undo_redo(&h, &b, &row, &col, &modified);
    check("redo to saved text", modified == 0);

    for (i = 0; i < 150; i++)
        add_char(&h, &b, &modified, 'x');
    steps = 0;
    while (undo_undo(&h, &b, &row, &col, &modified) == 0)
        steps++;
    check("keeps the last 100 steps", steps == UNDO_MAX_STEPS);

    undo_begin(&h, &b, 0, 0, modified);
    undo_free(&h);
    buffer_free(&b);
    printf("%s\n", failures == 0 ? "ALL OK" : "SOME TESTS FAILED");
    return failures != 0;
}

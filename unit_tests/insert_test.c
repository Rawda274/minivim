#include <stdio.h>
#include "insert.h"

static void show(const char *what, const Buffer *b, size_t row, size_t col)
{
    size_t i;

    printf("%-12s row=%zu col=%zu |", what, row, col);
    for (i = 0; i < b->count; i++)
        printf(" [%s]", b->lines[i].text);
    printf("\n");
}

int main(void)
{
    Buffer b;
    size_t row = 0, col = 0, i;
    const char *s = "hello";

    if (buffer_init(&b) != 0)
        return 1;
    for (i = 0; s[i] != '\0'; i++)
        insert_char(&b, &row, &col, s[i]);
    show("typed", &b, row, col);            /* row=0 col=5 [hello] */

    col = 2;
    insert_newline(&b, &row, &col);
    show("enter", &b, row, col);            /* row=1 col=0 [he] [llo] */

    insert_backspace(&b, &row, &col);
    show("join", &b, row, col);             /* row=0 col=2 [hello] */

    insert_backspace(&b, &row, &col);
    show("bs middle", &b, row, col);        /* row=0 col=1 [hllo] */

    insert_leave(&col);
    show("esc", &b, row, col);              /* row=0 col=0 [hllo] */

    insert_backspace(&b, &row, &col);
    show("bs at start", &b, row, col);      /* unchanged */

    insert_char(&b, &row, &col, '\t');
    show("tab ignored", &b, row, col);      /* unchanged */

    buffer_free(&b);
    return 0;
}
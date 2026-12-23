#include <stdio.h>
#include "buffer.h"

static void show(const char *what, const Buffer *b)
{
    size_t i;

    printf("%-6s count=%zu |", what, b->count);
    for (i = 0; i < b->count; i++)
        printf(" [%s]", b->lines[i].text);
    printf("\n");
}

int main(void)
{
    Buffer a, c;

    if (buffer_init(&a) != 0)
        return 1;
    line_insert_char(&a.lines[0], 0, 'h');
    line_insert_char(&a.lines[0], 1, 'i');
    buffer_insert_line(&a, 1);
    line_insert_char(&a.lines[1], 0, 'x');

    if (buffer_clone(&c, &a) != 0)
        return 1;
    show("orig", &a);                       /* [hi] [x] */
    show("clone", &c);                      /* [hi] [x] */

    line_insert_char(&a.lines[0], 2, '!');  /* change ONLY the original */
    show("orig", &a);                       /* [hi!] [x] */
    show("clone", &c);                      /* [hi] [x]  <- unchanged */

    buffer_free(&a);
    buffer_free(&c);
    return 0;
}
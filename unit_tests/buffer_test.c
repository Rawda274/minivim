#include <stdio.h>
#include "buffer.h"

int main(void)
{
    Line l;
    int i;

    if (line_init(&l) != 0)
        return 1;
    line_insert_char(&l, 0, 'a');
    line_insert_char(&l, 1, 'c');
    line_insert_char(&l, 1, 'b');
    printf("%s (len=%zu)\n", l.text, l.length);
    for (i = 0; i < 100; i++)
        line_insert_char(&l, l.length, 'x');
    printf("len=%zu cap=%zu\n", l.length, l.capacity);
    line_delete_char(&l, 0);
    printf("after delete: len=%zu first=%c\n", l.length, l.text[0]);
    line_free(&l);
    return 0;
}

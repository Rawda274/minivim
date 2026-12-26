#include <stdio.h>
#include "buffer.h"

static void print_buffer(const Buffer *b)
{
    size_t i;

    printf("count=%zu:", b->count);
    for (i = 0; i < b->count; i++)
        printf(" [%s]", b->lines[i].text);
    printf("\n");
}

int main(void)
{
    Buffer b;
    size_t i;

    if (buffer_init(&b) != 0)
        return 1;
    print_buffer(&b);                       /* count=1: [] */

    line_insert_char(&b.lines[0], 0, 'a');
    buffer_insert_line(&b, 1);
    line_insert_char(&b.lines[1], 0, 'c');
    buffer_insert_line(&b, 1);
    line_insert_char(&b.lines[1], 0, 'b');
    print_buffer(&b);                       /* count=3: [a] [b] [c] */

    buffer_delete_line(&b, 1);
    print_buffer(&b);                       /* count=2: [a] [c] */

    for (i = 0; i < 100; i++)
        buffer_insert_line(&b, b.count);
    printf("count=%zu cap=%zu\n", b.count, b.capacity);  /* 102, 128 */

    buffer_free(&b);
    return 0;
}
#include <stdio.h>
#include "buffer.h"

int main(void)
{
    Line a, b;
    const char *s = "hello";
    size_t i;

    if (line_init(&a) != 0)
        return 1;
    for (i = 0; s[i] != '\0'; i++)
        line_insert_char(&a, a.length, s[i]);

    if (line_split(&a, 2, &b) != 0)
        return 1;
    printf("a=%s b=%s\n", a.text, b.text);       /* a=he b=llo */

    if (line_join(&a, &b) != 0)
        return 1;
    printf("joined=%s len=%zu\n", a.text, a.length);  /* hello 5 */

    line_free(&a);
    line_free(&b);
    return 0;
}
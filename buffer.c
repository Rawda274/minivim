
#include <stdlib.h>
#include <string.h>
#include "buffer.h"

int line_init(Line *line)
{
    line->text = malloc(16);
    if (line->text == NULL){
       line->length =0;
       line->capacity =0;
       return -1;
     }
    line->text[0] = '\0';
    line->length = 0;
    line->capacity = 16;
    return 0;
}

void line_free(Line *line)
{
    free(line->text);
    line->text = NULL;
    line->length = 0;
    line->capacity = 0;
}


#include <stdlib.h>
#include <string.h>
#include "buffer.h"

static int line_reserve(Line *line, size_t needed)
{
  size_t new_cap = line->capacity;
  char *tmp;

  if (needed <= line->capacity)
    return 0;
  if (new_cap == 0)
    new_cap = 16;
  while (new_cap < needed)
    new_cap *=2;
  tmp = realloc(line->text, new_cap);
  if (tmp == NULL)
     return -1;
  line->text = tmp;
  line->capacity = new_cap;
  return 0;
}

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

int line_insert_char(Line *line, size_t col,char c){
    char *tmp;
    size_t new_cap;
    if (col > line->length)
      return -1;
    if(line->length + 2 > line->capacity){
      new_cap = line->capacity * 2;
      tmp = realloc(line->text, new_cap);
      if (tmp == NULL)
       return -1;
      line->text = tmp;
      line->capacity = new_cap;

    }

   memmove(line->text + col + 1, line->text + col, line->length - col + 1);
   line->text[col] = c;
   line->length++;
   return 0;
}

int line_delete_char(Line *line, size_t col){
    if (col >= line->length)
       return -1;
    memmove(line->text + col, line->text + col +1, line->length - col);
    line->length--;
    return 0;
}

int line_split(Line *line, size_t col, Line *tail)
{
  size_t n;

  if (col > line->length)
    return -1;
  if (line_init(tail) != 0)
    return -1;

  n = line->length - col;
  if (line_reserve(tail, n+1) != 0) {
    line_free(tail);
    return -1;
  }
  memcpy(tail->text, line->text + col, n);
  tail->text[n] = '\0';
  tail->length = n;

  line->text[col] = '\0';
  line->length = col;
  return 0;
}

int line_join(Line *dst, const Line *src)
{
    if (line_reserve(dst, dst->length + src->length + 1) != 0)
        return -1;
    memcpy(dst->text + dst->length, src->text, src->length + 1);
    dst->length += src->length;
    return 0;
}
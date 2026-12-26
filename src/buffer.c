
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

static int buffer_reserve(Buffer *b, size_t needed)
{
    size_t new_cap = b->capacity;
    Line *tmp;

    if (needed <= b->capacity)
        return 0;
    if (new_cap == 0)
        new_cap = 16;
    while (new_cap < needed)
        new_cap *= 2;
    tmp = realloc(b->lines, new_cap * sizeof(Line));
    if (tmp == NULL)
        return -1;
    b->lines = tmp;
    b->capacity = new_cap;
    return 0;
}

int buffer_init(Buffer *b)
{
    b->lines = NULL;
    b->count = 0;
    b->capacity = 0;
    if (buffer_reserve(b, 1) != 0)
        return -1;
    if (line_init(&b->lines[0]) != 0) {
        free(b->lines);
        b->lines = NULL;
        b->capacity = 0;
        return -1;
    }
    b->count = 1;
    return 0;
}

void buffer_free(Buffer *b)
{
    size_t i;

    for (i = 0; i < b->count; i++)
        line_free(&b->lines[i]);
    free(b->lines);
    b->lines = NULL;
    b->count = 0;
    b->capacity = 0;
}

int buffer_insert_line(Buffer *b, size_t at)
{
    Line fresh;

    if (at > b->count)
        return -1;
    if (line_init(&fresh) != 0)
        return -1;
    if (buffer_reserve(b, b->count + 1) != 0) {
        line_free(&fresh);
        return -1;
    }
    memmove(b->lines + at + 1, b->lines + at,
            (b->count - at) * sizeof(Line));
    b->lines[at] = fresh;
    b->count++;
    return 0;
}

int buffer_delete_line(Buffer *b, size_t at)
{
    if (at >= b->count)
        return -1;
    if (b->count == 1) {
        b->lines[0].text[0] = '\0';
        b->lines[0].length = 0;
        return 0;
    }
    line_free(&b->lines[at]);
    memmove(b->lines + at, b->lines + at + 1,
            (b->count - at - 1) * sizeof(Line));
    b->count--;
    return 0;
}

int buffer_split_line(Buffer *b, size_t row, size_t col)
{
    Line tail;

    if (row >= b->count || col > b->lines[row].length)
        return -1;
    if (buffer_reserve(b, b->count + 1) != 0)
        return -1;
    if (line_split(&b->lines[row], col, &tail) != 0)
        return -1;
    memmove(b->lines + row + 2, b->lines + row + 1,
            (b->count - row - 1) * sizeof(Line));
    b->lines[row + 1] = tail;
    b->count++;
    return 0;
}

int buffer_join_with_next(Buffer *b, size_t row)
{
    if (row + 1 >= b->count)
        return -1;
    if (line_join(&b->lines[row], &b->lines[row + 1]) != 0)
        return -1;
    return buffer_delete_line(b, row + 1);
}

int buffer_clone(Buffer *dst, const Buffer *src)
{
    size_t i;

    if (buffer_init(dst) != 0)
        return -1;
    for (i = 0; i < src->count; i++) {
        if (i > 0 && buffer_insert_line(dst, dst->count) != 0)
            goto fail;
        if (line_join(&dst->lines[i], &src->lines[i]) != 0)
            goto fail;
    }
    return 0;
fail:
    buffer_free(dst);
    return -1;
}

int buffer_equal(const Buffer *a, const Buffer *b)
{
    size_t i;

    if (a->count != b->count)
        return 0;
    for (i = 0; i < a->count; i++) {
        if (a->lines[i].length != b->lines[i].length)
            return 0;
        if (memcmp(a->lines[i].text, b->lines[i].text,
                   a->lines[i].length) != 0)
            return 0;
    }
    return 1;
}
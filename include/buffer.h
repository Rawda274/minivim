#ifndef BUFFER_H
#define BUFFER_H

#include <stddef.h>

typedef struct {
    char  *text;      /* characters of the line, always ends with '\0' */
    size_t length;    /* number of characters stored (without '\0') */
    size_t capacity;  /* number of bytes allocated */
} Line;

typedef struct {
    Line  *lines;     /* dynamic array of lines */
    size_t count;     /* number of lines stored */
    size_t capacity;  /* number of lines allocated */
} Buffer;

int  line_init(Line *line);
void line_free(Line *line);
int  line_insert_char(Line *line, size_t col, char c);
int  line_delete_char(Line *line, size_t col);
int line_split(Line *line, size_t col, Line *tail);
int line_join(Line *dst, const Line *src);

int  buffer_init(Buffer *b);
void buffer_free(Buffer *b);
int  buffer_insert_line(Buffer *b, size_t at);
int  buffer_delete_line(Buffer *b, size_t at);

int  buffer_split_line(Buffer *b, size_t row, size_t col);
int  buffer_join_with_next(Buffer *b, size_t row);

int  buffer_clone(Buffer *dst, const Buffer *src);

int  buffer_equal(const Buffer *a, const Buffer *b);
#endif

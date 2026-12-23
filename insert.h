#ifndef INSERT_H
#define INSERT_H

#include <stddef.h>
#include "buffer.h"

/* Each function updates *row / *col to the new cursor position.
   Return 0 on success (also when the key is ignored),
   -1 on out of memory or an invalid position (nothing changes). */
int  insert_char(Buffer *b, size_t *row, size_t *col, int key);
int  insert_newline(Buffer *b, size_t *row, size_t *col);
int  insert_backspace(Buffer *b, size_t *row, size_t *col);
void insert_leave(size_t *col);   /* Esc: cursor moves one step left */

#endif
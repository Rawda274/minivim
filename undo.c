#include <stdlib.h>
#include "undo.h"

int buffer_equal(const Buffer *a, const Buffer *b);

void clear_redo(UndoHistory *h)
{
    size_t i;

    for (i = 0; i < h->redo_count; i++) {
        buffer_free(&h->redo[i].buf);
    }
    h->redo_count = 0;
}

void remove_oldest(UndoHistory *h)
{
    size_t i;

    buffer_free(&h->undo[0].buf);
    for (i = 1; i < h->undo_count; i++) {
        h->undo[i - 1] = h->undo[i];
    }
    h->undo_count--;
}

void fix_cursor(const Buffer *b, size_t *row, size_t *col)
{
    size_t len;

    if (*row >= b->count) {
        *row = b->count - 1;
    }
    len = b->lines[*row].length;
    if (len == 0) {
        *col = 0;
    } else if (*col >= len) {
        *col = len - 1;
    }
}

int undo_init(UndoHistory *h)
{
    h->undo_count = 0;
    h->redo_count = 0;
    h->has_pending = 0;
    h->undo_cap = UNDO_MAX_STEPS;
    h->redo_cap = UNDO_MAX_STEPS;

    h->undo = malloc(UNDO_MAX_STEPS * sizeof(UndoState));
    h->redo = malloc(UNDO_MAX_STEPS * sizeof(UndoState));
    if (h->undo == NULL || h->redo == NULL) {
        free(h->undo);
        free(h->redo);
        h->undo = NULL;
        h->redo = NULL;
        return -1;
    }
    return 0;
}

void undo_free(UndoHistory *h)
{
    size_t i;

    for (i = 0; i < h->undo_count; i++) {
        buffer_free(&h->undo[i].buf);
    }
    h->undo_count = 0;
    clear_redo(h);

    if (h->has_pending == 1) {
        buffer_free(&h->pending.buf);
        h->has_pending = 0;
    }

    free(h->undo);
    free(h->redo);
    h->undo = NULL;
    h->redo = NULL;
}

int undo_begin(UndoHistory *h, const Buffer *b,
               size_t row, size_t col, int modified)
{
    if (h->has_pending == 1) {
        buffer_free(&h->pending.buf);
        h->has_pending = 0;
    }
    if (buffer_clone(&h->pending.buf, b) != 0) {
        return -1;
    }
    h->pending.row = row;
    h->pending.col = col;
    h->pending.modified = modified;
    h->has_pending = 1;
    return 0;
}

int undo_end(UndoHistory *h, const Buffer *b)
{
    if (h->has_pending == 0) {
        return 0;
    }
    h->has_pending = 0;

    if (buffer_equal(&h->pending.buf, b)) {
        buffer_free(&h->pending.buf);
        return 0;
    }

    clear_redo(h);
    if (h->undo_count == UNDO_MAX_STEPS) {
        remove_oldest(h);
    }
    h->undo[h->undo_count] = h->pending;
    h->undo_count++;
    return 1;
}

int undo_undo(UndoHistory *h, Buffer *b,
              size_t *row, size_t *col, int *modified)
{
    UndoState old;
    UndoState current;

    if (h->undo_count == 0) {
        return 1;
    }

    h->undo_count--;
    old = h->undo[h->undo_count];

    current.buf = *b;
    current.row = old.row;
    current.col = old.col;
    current.modified = *modified;
    h->redo[h->redo_count] = current;
    h->redo_count++;

    *b = old.buf;
    *row = old.row;
    *col = old.col;
    *modified = old.modified;
    fix_cursor(b, row, col);
    return 0;
}

int undo_redo(UndoHistory *h, Buffer *b,
              size_t *row, size_t *col, int *modified)
{
    UndoState next;
    UndoState current;

    if (h->redo_count == 0) {
        return 1;
    }

    h->redo_count--;
    next = h->redo[h->redo_count];

    current.buf = *b;
    current.row = next.row;
    current.col = next.col;
    current.modified = *modified;
    h->undo[h->undo_count] = current;
    h->undo_count++;

    *b = next.buf;
    *row = next.row;
    *col = next.col;
    *modified = next.modified;
    fix_cursor(b, row, col);
    return 0;
}

void undo_mark_saved(UndoHistory *h)
{
    size_t i;

    for (i = 0; i < h->undo_count; i++) {
        h->undo[i].modified = 1;
    }
    for (i = 0; i < h->redo_count; i++) {
        h->redo[i].modified = 1;
    }
}

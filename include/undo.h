#ifndef UNDO_H
#define UNDO_H

#include <stddef.h>
#include "buffer.h"

#define UNDO_MAX_STEPS 100

/* Design decision: snapshots. Before a change we save a full copy of the
   buffer (buffer_clone) + cursor + modified flag. The fields below are
   owned by undo.c and may be changed by its author, but the function
   signatures below are the contract and must NOT change. */
typedef struct {
    Buffer buf;
    size_t row, col;
    int    modified;
} UndoState;

typedef struct {
    UndoState *undo;  size_t undo_count, undo_cap;
    UndoState *redo;  size_t redo_count, redo_cap;
    UndoState  pending;
    int        has_pending;
} UndoHistory;

int  undo_init(UndoHistory *h);
void undo_free(UndoHistory *h);

/* Call BEFORE a change (x, dd, or entering Insert with i/a/o/O). */
int  undo_begin(UndoHistory *h, const Buffer *b,
                size_t row, size_t col, int modified);

/* Call AFTER the change (right after x/dd, or on Esc from Insert).
   Returns 1 if a step was recorded, 0 if nothing actually changed
   (the snapshot is discarded), -1 on out of memory. */
int  undo_end(UndoHistory *h, const Buffer *b);

/* Return 0 = done, 1 = nothing to undo/redo (show a message), -1 = error.
   On 0 they restore the buffer, cursor and modified flag. */
int  undo_undo(UndoHistory *h, Buffer *b,
               size_t *row, size_t *col, int *modified);
int  undo_redo(UndoHistory *h, Buffer *b,
               size_t *row, size_t *col, int *modified);

/* Call after a successful :w so undo knows where the saved point is. */
void undo_mark_saved(UndoHistory *h);

#endif
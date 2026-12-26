#ifndef EDITOR_H
#define EDITOR_H

#include <stddef.h>
#include "buffer.h"
#include "undo.h"

#define SCREEN_ROWS 24          /* fixed window: 24 x 80 */
#define SCREEN_COLS 80
#define TEXT_ROWS   (SCREEN_ROWS - 1)   /* last row = status bar */

typedef enum { MODE_NORMAL, MODE_INSERT, MODE_COMMAND } Mode;

/* All positions are 0-based. Only display.c converts to 1-based.
   Normal mode:  col in [0, len-1]  (0 on an empty line).
   Insert mode:  col in [0, len]    (may sit after the last char). */
typedef struct {
    Buffer      buf;
    UndoHistory undo;
    Mode        mode;
    size_t      row, col;
    size_t      want_col;       /* remembered column for j / k */
    size_t      top_row;        /* first visible line (vertical scroll) */
    size_t      left_col;       /* first visible column (horizontal scroll) */
    char        filename[256];
    int         modified;
    char        msg[128];
    int         running;
} Editor;

#endif
#ifndef COMMAND_H
#define COMMAND_H

#include <stddef.h>
#include "buffer.h"

typedef enum {
    CMD_CONTINUE = 0,
    CMD_QUIT
} CommandResult;

/* Runs the text typed after ':'.
   *modified is cleared after a successful save.
   A message for the status bar is written into msg ("" if none). */
CommandResult command_execute(const char *input, const Buffer *buf,
                              const char *filename, int *modified,
                              char *msg, size_t msg_size);

#endif
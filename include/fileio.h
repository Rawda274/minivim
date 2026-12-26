#ifndef FILEIO_H
#define FILEIO_H

#include "buffer.h"

typedef enum {
    FILE_OK = 0,
    FILE_NEW,
    FILE_ERR_IO,
    FILE_ERR_MEMORY,
    FILE_ERR_UNSUPPORTED
} FileStatus;

/* On FILE_OK or FILE_NEW the buffer is ready to use.
   On any error the buffer is NOT valid (already freed). */
FileStatus file_load(Buffer *b, const char *path);
FileStatus file_save(const Buffer *b, const char *path);

#endif
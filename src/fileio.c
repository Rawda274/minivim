#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fileio.h"

FileStatus file_load(Buffer *b, const char *path)
{
    FILE *fp;
    int c;
    int last = EOF;
    FileStatus status = FILE_OK;

    fp = fopen(path, "rb");
    if (fp == NULL) {
        if (errno != ENOENT)
            return FILE_ERR_IO;
        if (buffer_init(b) != 0)
            return FILE_ERR_MEMORY;
        return FILE_NEW;
    }
    if (buffer_init(b) != 0) {
        fclose(fp);
        return FILE_ERR_MEMORY;
    }

    while ((c = fgetc(fp)) != EOF) {
        last = c;
        if (c == '\n') {
            if (buffer_insert_line(b, b->count) != 0) {
                status = FILE_ERR_MEMORY;
                break;
            }
        } else if (c >= 32 && c <= 126) {
            Line *cur = &b->lines[b->count - 1];
            if (line_insert_char(cur, cur->length, (char)c) != 0) {
                status = FILE_ERR_MEMORY;
                break;
            }
        } else {
            status = FILE_ERR_UNSUPPORTED;
            break;
        }
    }
    if (status == FILE_OK && ferror(fp))
        status = FILE_ERR_IO;
    fclose(fp);

    if (status != FILE_OK) {
        buffer_free(b);
        return status;
    }
    if (last == '\n' && b->count > 1)
        buffer_delete_line(b, b->count - 1);
    return FILE_OK;
}

FileStatus file_save(const Buffer *b, const char *path)
{
    size_t i;
    size_t len = strlen(path);
    char *tmp_path = malloc(len + 5);
    FILE *fp;
    int ok = 1;

    if (tmp_path == NULL)
        return FILE_ERR_MEMORY;
    memcpy(tmp_path, path, len);
    memcpy(tmp_path + len, ".tmp", 5);

    fp = fopen(tmp_path, "wb");
    if (fp == NULL) {
        free(tmp_path);
        return FILE_ERR_IO;
    }
    for (i = 0; i < b->count && ok; i++) {
        const Line *ln = &b->lines[i];
        if (fwrite(ln->text, 1, ln->length, fp) != ln->length ||
            fputc('\n', fp) == EOF)
            ok = 0;
    }
    if (fclose(fp) != 0)
        ok = 0;
    if (ok && rename(tmp_path, path) != 0)
        ok = 0;
    if (!ok)
        remove(tmp_path);
    free(tmp_path);
    return ok ? FILE_OK : FILE_ERR_IO;
}
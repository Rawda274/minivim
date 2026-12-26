#include <stdio.h>
#include <string.h>
#include "command.h"
#include "fileio.h"

static int save_buffer(const Buffer *buf, const char *filename,
                       int *modified, char *msg, size_t msg_size)
{
    if (file_save(buf, filename) != FILE_OK) {
        snprintf(msg, msg_size, "E212: Can't write file \"%s\"", filename);
        return -1;
    }
    *modified = 0;
    snprintf(msg, msg_size, "\"%s\" %zuL written", filename, buf->count);
    return 0;
}

CommandResult command_execute(const char *input, const Buffer *buf,
                              const char *filename, int *modified,
                              char *msg, size_t msg_size)
{
    char cmd[64];
    size_t len;

    if (input == NULL || buf == NULL || filename == NULL ||
        modified == NULL || msg == NULL || msg_size == 0)
        return CMD_CONTINUE;
    msg[0] = '\0';

    while (*input == ' ')
        input++;
    len = strlen(input);
    while (len > 0 && input[len - 1] == ' ')
        len--;

    if (len == 0)
        return CMD_CONTINUE;
    if (len >= sizeof cmd) {
        snprintf(msg, msg_size, "E492: Not an editor command");
        return CMD_CONTINUE;
    }
    memcpy(cmd, input, len);
    cmd[len] = '\0';

    if (strcmp(cmd, "w") == 0) {
        save_buffer(buf, filename, modified, msg, msg_size);
        return CMD_CONTINUE;
    }
    if (strcmp(cmd, "q") == 0) {
        if (*modified) {
            snprintf(msg, msg_size,
                     "E37: No write since last change (add ! to override)");
            return CMD_CONTINUE;
        }
        return CMD_QUIT;
    }
    if (strcmp(cmd, "q!") == 0)
        return CMD_QUIT;
    if (strcmp(cmd, "wq") == 0) {
        if (save_buffer(buf, filename, modified, msg, msg_size) == 0)
            return CMD_QUIT;
        return CMD_CONTINUE;
    }
    snprintf(msg, msg_size, "E492: Not an editor command: %s", cmd);
    return CMD_CONTINUE;
}
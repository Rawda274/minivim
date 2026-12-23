#include <stdio.h>
#include "command.h"

static void run(const char *input, const Buffer *b, int *modified)
{
    char msg[128];
    CommandResult r = command_execute(input, b, "cmd_test.txt",
                                      modified, msg, sizeof msg);
    printf(":%-4s -> %-4s modified=%d msg=\"%s\"\n", input,
           r == CMD_QUIT ? "QUIT" : "stay", *modified, msg);
}

int main(void)
{
    Buffer b;
    int modified = 1;

    if (buffer_init(&b) != 0)
        return 1;
    line_insert_char(&b.lines[0], 0, 'h');
    line_insert_char(&b.lines[0], 1, 'i');

    run("q", &b, &modified);      /* stay, E37, modified=1 */
    run("abc", &b, &modified);    /* stay, E492 */
    run("", &b, &modified);       /* stay, no message */
    run("w", &b, &modified);      /* stay, modified=0 */
    run("q", &b, &modified);      /* QUIT */
    modified = 1;
    run("q!", &b, &modified);     /* QUIT, modified stays 1 */
    run("wq", &b, &modified);     /* QUIT, modified=0 */

    buffer_free(&b);
    return 0;
}
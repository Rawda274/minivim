#ifndef EDITOR_LOOP_H
#define EDITOR_LOOP_H

#include "editor.h"

int editor_init(Editor *ed , const char *filename);
void editor_run(Editor *ed);
void editor_free(Editor *ed);

#endif
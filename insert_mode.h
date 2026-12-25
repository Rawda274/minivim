#ifndef INSERT_MODE_H
#define INSERT_MODE_H

#include "editor.h"

void insert_mode_enter(Editor *ed, int after);
void insert_mode_handle_key(Editor *ed, int key);
void insert_mode_open_line(Editor *ed, int below);

#endif
# Mini-Vim

A small Vim clone in C (CS221 course project).

## Build
    make            # builds ./minivim
    make asan       # builds ./minivim_asan with AddressSanitizer
    make clean

## Run
    ./minivim <filename>

## Tests
    make unit-tests # module tests (buffer, insert, command, ...)
    make test       # keystroke-script tests in tests/*/ (compared with real Vim)

Each folder in tests/ has: start.txt, keys.txt (keystroke script),
expected.txt (generated with real Vim using: vim -u DEFAULTS -s keys.txt).
Generate a new expected file with: sh tests/gen_expected.sh NAME

## Files
buffer.c/.h  text storage (growable lines)     fileio.c/.h  load / save
insert.c/.h  insert-mode editing               command.c/.h :w :q :wq :q!
undo.c/.h    undo / redo                       editor.h     shared Editor state
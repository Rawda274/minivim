# Mini-Vim

A small modal text editor written in C11 (CS221 course project).
It uses only the C standard library and the provided vim_io.h.

## Build and run
    make                   # builds ./minivim
    ./minivim <filename>   # opens the file (created on first save)
    make clean             # removes build files

## Keys
| Keys | Action |
|---|---|
| `h` `j` `k` `l` | move left, down, up, right |
| `0` `$` `gg` `G` `w` `b` | line, file and word motions |
| `i` `a` `o` `O` | enter Insert mode |
| `Esc` | back to Normal mode |
| `x` `dd` | delete character / line |
| `u` `Ctrl-R` | undo / redo (100 steps) |
| `/text` then Enter, `n` | search forward / next match |
| `:w` `:q` `:wq` `:q!` | save, quit, save and quit, quit without saving |

## Tests
    make test                     # keystroke-script tests in tests/
    make unit-tests               # module tests with AddressSanitizer
    make asan && sh tests/fuzz.sh # random keystrokes

Each folder in tests/ has start.txt, keys.txt and expected.txt
(generated with real Vim).

## Folders
    src/         source files (.c)
    include/     header files (.h), including vim_io.h (unchanged)
    unit_tests/  module tests
    tests/       keystroke-script tests

## Limitations
- Fixed window size: 24 rows x 80 columns.
- Only printable ASCII; files with tabs or other bytes are refused.

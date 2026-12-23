#!/bin/sh
# usage: sh tests/gen_expected.sh NAME
t="tests/$1"
cp "$t/start.txt" /tmp/vim_exp.txt
vim -u DEFAULTS -i NONE -s "$t/keys.txt" /tmp/vim_exp.txt
cp /tmp/vim_exp.txt "$t/expected.txt"
echo "--- expected.txt for $1 ---"
cat "$t/expected.txt"
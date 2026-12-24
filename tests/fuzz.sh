#!/bin/sh
RUNS=${1:-200}
BIN=./minivim_asan
DIR=$(mktemp -d)
i=1
while [ "$i" -le "$RUNS" ]; do
    printf 'hello world\n  second line\n\nlast\n' > "$DIR/file.txt"
    if [ $((i % 2)) -eq 0 ]; then
        LC_ALL=C tr -dc 'hjklxdiaoOuAB \n\022\033\177' < /dev/urandom | head -c 1500 > "$DIR/keys"
    else
        head -c 1500 /dev/urandom > "$DIR/keys"
    fi
    $BIN "$DIR/file.txt" < "$DIR/keys" > /dev/null 2> "$DIR/err"
    code=$?
    if [ "$code" -ne 0 ] || [ -s "$DIR/err" ]; then
        cp "$DIR/keys" fuzz_failed_keys.txt
        echo "FAILED at run $i (exit code $code). Keys: fuzz_failed_keys.txt"
        head -20 "$DIR/err"
        rm -rf "$DIR"
        exit 1
    fi
    i=$((i + 1))
done
rm -rf "$DIR"
echo "fuzz: $RUNS runs OK"

#!/bin/sh
# Runs every test folder: start.txt + keys.txt -> compare with expected.txt
if [ ! -x ./minivim ]; then
    echo "minivim is not built yet. Run: make"
    exit 1
fi
pass=0
fail=0
for d in tests/*/; do
    name=$(basename "$d")
    cp "$d/start.txt" /tmp/mv_out.txt
    timeout 5 ./minivim /tmp/mv_out.txt < "$d/keys.txt" > /dev/null 2>&1
    if diff -q /tmp/mv_out.txt "$d/expected.txt" > /dev/null; then
        echo "PASS $name"
        pass=$((pass + 1))
    else
        echo "FAIL $name"
        fail=$((fail + 1))
    fi
done
echo "passed=$pass failed=$fail"
[ "$fail" -eq 0 ]
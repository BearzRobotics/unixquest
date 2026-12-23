#!/bin/bash
set -eu
if [ "$#" -ne 2 ]; then
    echo "usage: tally WORD FILE" >&2
    exit 2
fi
word=$1
target=$2
rc=0
n=$(grep -c -F -- "$word" "$target" 2>/dev/null) || rc=$?
if [ "$rc" -gt 1 ]; then
    echo "cannot read $target"
    exit 3
fi
echo "$n"

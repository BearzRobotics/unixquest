#!/usr/bin/env bash
if [ "$#" -ne 2 ]; then
  echo "usage: hasword WORD FILE" >&2
  exit 2
fi
word=$1
target=$2
grep -q -F -- "$word" "$target" 2> /dev/null
st=$?
if [ "$st" -eq 0 ]; then
  echo "found"
elif [ "$st" -eq 1 ]; then
  echo "not found"
  exit 1
else
  echo "cannot search $target"
  exit 3
fi

#!/usr/bin/env bash
if [ "$#" -ne 1 ]; then
  echo "usage: describe PATH" >&2
  exit 2
fi
p=$1
if [ ! -e "$p" ]; then
  echo "$p: missing"
  exit 1
fi
if [ -d "$p" ]; then
  n=$(ls -A -- "$p" | wc -l)
  if [ "$n" -eq 0 ]; then
    echo "$p: empty folder"
  else
    echo "$p: folder, $n items"
  fi
else
  size=$(wc -c < "$p")
  name=${p##*/}
  if [ "$size" -eq 0 ]; then
    echo "$p: empty file"
  elif [[ $name == .* ]]; then
    echo "$p: hidden file, $size bytes"
  else
    echo "$p: file, $size bytes"
  fi
fi

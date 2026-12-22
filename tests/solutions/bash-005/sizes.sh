#!/usr/bin/env bash
if [ "$#" -ne 1 ]; then
  echo "usage: sizes DIR" >&2
  exit 2
fi
dir=$1
if [ ! -d "$dir" ]; then
  echo "$dir: not a folder"
  exit 1
fi
total=0
count=0
shopt -s dotglob nullglob
for p in "$dir"/*; do
  [ -f "$p" ] || continue
  size=$(wc -c < "$p")
  echo "${p##*/}: $size"
  total=$((total + size))
  count=$((count + 1))
done
echo "total: $total bytes in $count files"

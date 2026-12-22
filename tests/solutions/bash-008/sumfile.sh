#!/usr/bin/env bash
set -u
if [ "$#" -ne 1 ]; then
  echo "usage: sumfile FILE" >&2
  exit 2
fi
target=$1
trap 'echo "end of report"' EXIT
if [ ! -f "$target" ] || [ ! -r "$target" ]; then
  echo "$target: cannot read"
  exit 1
fi
sum=0
skipped=0
n=0
while IFS= read -r line || [ -n "$line" ]; do
  n=$((n + 1))
  read -r row <<< "$line"
  [ -z "$row" ] && continue
  if [[ $row =~ ^-?[0-9]+$ ]]; then
    sum=$((sum + row))
  else
    echo "line $n: not a number"
    skipped=$((skipped + 1))
  fi
done < "$target"
echo "sum: $sum"
echo "skipped: $skipped"

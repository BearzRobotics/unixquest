#!/usr/bin/env bash
if [ "$#" -gt 1 ]; then
  echo "usage: scores [FILE]" >&2
  exit 2
fi
source=/dev/stdin
if [ "$#" -eq 1 ]; then
  source=$1
  if [ ! -f "$source" ]; then
    echo "$source: not a file"
    exit 1
  fi
fi
count=0
total=0
best_name=""
best_score=0
while IFS= read -r line || [ -n "$line" ]; do
  read -r row <<< "$line"
  if [ -z "$row" ] || [[ $row == \#* ]]; then
    continue
  fi
  IFS=, read -r name score <<< "$row"
  read -r name <<< "$name"
  read -r score <<< "$score"
  echo "$name: $score"
  count=$((count + 1))
  total=$((total + score))
  if [ "$count" -eq 1 ] || [ "$score" -gt "$best_score" ]; then
    best_name=$name
    best_score=$score
  fi
done < "$source"
if [ "$count" -eq 0 ]; then
  echo "no scores"
  exit 1
fi
echo "count: $count"
echo "average: $((total / count))"
echo "best: $best_name ($best_score)"

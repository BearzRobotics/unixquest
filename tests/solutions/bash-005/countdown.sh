#!/usr/bin/env bash
if [ "$#" -ne 1 ]; then
  echo "usage: countdown N" >&2
  exit 2
fi
n=$1
while [ "$n" -gt 0 ]; do
  echo "$n"
  n=$((n - 1))
done
echo "liftoff"

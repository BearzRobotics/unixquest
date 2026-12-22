#!/usr/bin/env bash
toF() {
  echo $(( $1 * 9 / 5 + 32 ))
}
maxOf() {
  local best=$1 x
  for x in "$@"; do
    if [ "$x" -gt "$best" ]; then best=$x; fi
  done
  echo "$best"
}
minOf() {
  local best=$1 x
  for x in "$@"; do
    if [ "$x" -lt "$best" ]; then best=$x; fi
  done
  echo "$best"
}
if [ "$#" -eq 0 ]; then
  echo "usage: convert CELSIUS..." >&2
  exit 2
fi
for c in "$@"; do
  echo "${c}C = $(toF "$c")F"
done
echo "hottest: $(maxOf "$@")C"
echo "coldest: $(minOf "$@")C"

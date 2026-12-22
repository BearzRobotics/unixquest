#!/usr/bin/env bash
upper=0
prefix=""
usage() { echo "usage: shout [-u] [-p PREFIX] WORD..." >&2; exit 2; }
while getopts ":up:" opt; do
  case "$opt" in
    u) upper=1 ;;
    p) prefix=$OPTARG ;;
    *) usage ;;
  esac
done
shift $((OPTIND - 1))
line="$*"
if [ "$upper" -eq 1 ]; then
  line=${line^^}
fi
printf '%s%s\n' "$prefix" "$line"

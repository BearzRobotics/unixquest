#!/usr/bin/env bash
n=$1
total=0
for (( i = 1; i <= n; i++ )); do total=$((total + i)); done
squares=""
for (( i = 1; i <= n; i++ )); do squares="$squares $((i * i))"; done
echo "sum: $total"
echo "squares:$squares"

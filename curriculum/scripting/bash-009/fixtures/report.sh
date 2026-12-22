#!/usr/bin/env bash
# report.sh N
# Prints the sum of the numbers 1 to N, and the first N squares.
# This script is broken on purpose. Find and fix the three kinds of problem.
n=$1
total=0
for (( i = 1; i < n; i++ )); do total=$((total + i))
squares=""
for (( i = 1; i < n; i++ )); do squares="$squares $((i * i))"; done
echo "sum: $totl"
echo "squares:$squares"

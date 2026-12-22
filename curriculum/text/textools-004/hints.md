# Hints

1. Use `-F,` so awk splits on commas, and `NR>1` to skip the header line.
2. The total: `awk -F, 'NR>1 { s += $3 } END { print s }' sales.csv > total.txt`.
3. For `big.txt`, combine tests with `&&`: `NR>1 && $3 >= 10`, and print `$1`.
4. For labels, print fields with text between them: `print $1 ": " $3`.
5. To count, add one to a variable in the action and print it in `END`: `{ n++ } END { print n }`.
6. For totals per item, use an array: `t[$2] += $3`, then `for (k in t) print k, t[k]` in `END`.
7. Pipe the last result through `sort` so the order is fixed, and check each file with `cat`.

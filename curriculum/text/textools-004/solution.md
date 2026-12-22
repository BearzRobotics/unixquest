# Solution

In the disposable lab only:

```console
$ awk -F, 'NR>1 { s += $3 } END { print s }' sales.csv > total.txt
$ awk -F, 'NR>1 && $3 >= 10 { print $1 }' sales.csv > big.txt
$ awk -F, 'NR>1 { print $1 ": " $3 }' sales.csv > labels.txt
$ awk -F, '$2 == "apples" { n++ } END { print n + 0 }' sales.csv > apples.txt
$ awk -F, 'NR>1 { t[$2] += $3 } END { for (k in t) print k, t[k] }' sales.csv | sort > items.txt
$ cat total.txt big.txt apples.txt items.txt
56
north
west
3
apples 20
pears 16
plums 20
```

Other correct programs exist. `grep -c apples sales.csv` would also count three, and a
`cut`/`sort`/`uniq` pipeline could make the item list. The checker only looks at the files.

# Solution

In the disposable lab only:

```console
$ tail -n +2 sales.csv | cut -d, -f2 | sort -u > items.txt
$ tail -n +2 sales.csv | cut -d, -f1 | sort -u | tr a-z A-Z > regions.txt
$ tail -n +2 sales.csv | sort -t, -k3 -n -r | head -n 3 > top3.txt
$ grep apples sales.csv | cut -d, -f1,3 > apples.txt
$ tail -n +2 sales.csv | wc -l > count.txt
$ cat items.txt regions.txt top3.txt apples.txt count.txt
apples
pears
plums
EAST
NORTH
SOUTH
WEST
west,plums,20
north,apples,12
north,pears,9
north,12
east,5
south,3
6
```

Other correct pipelines exist, for example `sort -u` in place of `sort | uniq`, or
`wc -l < file` with `tail`. The checker only looks at what each file contains.

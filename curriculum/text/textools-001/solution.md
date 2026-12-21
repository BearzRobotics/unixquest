# Solution

In the disposable lab only:

```console
$ sort votes.txt > sorted.txt
$ sort votes.txt | uniq > colours.txt
$ sort votes.txt | uniq | wc -l > count.txt
$ cat sorted.txt
blue
blue
blue
blue
green
green
red
red
red
yellow
$ cat colours.txt
blue
green
red
yellow
$ cat count.txt
4
```

`sort -u votes.txt > colours.txt` gives the same `colours.txt`, and
`wc -l < colours.txt > count.txt` counts the finished file. Any route that ends
in the same three files is accepted.

The common wrong turn is `uniq votes.txt`: the unsorted votes have no repeated
neighbours, so every line stays.

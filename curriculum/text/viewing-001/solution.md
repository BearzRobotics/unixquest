# Solution

In the disposable lab only:

```console
$ head -n 3 inventory.txt > first3.txt
$ tail -n 2 inventory.txt > last2.txt
$ wc -l < inventory.txt > lines.txt
$ head -n 5 inventory.txt | tail -n 1 > fifth.txt
$ cat fifth.txt
elderberries: 9
$ cat lines.txt
12
```

The count needs `<` because `wc -l inventory.txt` prints `12 inventory.txt`, and
the check wants only the number. When `wc` reads its input from the shell
instead of opening the file itself, it has no file name to print.

Line 5 is "the last of the first five". Any route to the same line is accepted; for
example `tail -n 8 inventory.txt | head -n 1` also gives line 5 of twelve.

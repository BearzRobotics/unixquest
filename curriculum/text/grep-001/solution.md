# Solution

In the disposable lab only:

```console
$ grep -i urgent todo.txt > urgent.txt
$ grep -v done todo.txt > open.txt
$ grep -c done todo.txt > done-count.txt
$ grep -rl garlic notes | sort > garlic-files.txt
$ cat done-count.txt
3
$ cat garlic-files.txt
notes/ideas.txt
notes/recipes/pasta.txt
notes/recipes/soup.txt
```

`grep -c` counts matching lines, not matching words: a line with `done` twice
counts once. The `sort` is needed because `grep -r` visits files in whatever order
the system lists them, which can change from machine to machine.

Other ways are accepted if the files end up the same, for example
`grep -ci done todo.txt` for the count.

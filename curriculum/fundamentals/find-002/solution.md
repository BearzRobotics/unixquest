# Solution

In the disposable lab only:

```console
$ find project -name '*.c' | sort > sources.txt
$ find project -type f -size +100c | sort > big.txt
$ find project -type d | sort > folders.txt
$ find project -name '*.log' -exec grep -l ERROR {} + > errors.txt
$ find project -type f | wc -l > count.txt
$ cat sources.txt big.txt errors.txt count.txt
project/src/main.c
project/src/util.c
project/docs/guide.txt
project/logs/app.log
project/src/main.c
project/logs/app.log
8
```

Other correct ways exist, for example `find project -type f -name '*.c' | sort`, or
`grep -rl ERROR project --include='*.log'` for `errors.txt`. The checker only looks at the
contents of each file.

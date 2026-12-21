# Solution

In the disposable lab only:

```console
$ ls fruit-* > list.txt
$ echo fruit-* > expanded.txt
$ cat list.txt
fruit-apple.txt
fruit-banana.txt
fruit-cherry.txt
$ cat expanded.txt
fruit-apple.txt fruit-banana.txt fruit-cherry.txt
```

`ls fruit-*.txt` also works, because every fruit file ends in `.txt`. The shell
expands the pattern, so `echo` and `ls` simply receive three arguments.

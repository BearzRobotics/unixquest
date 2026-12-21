# Solution

In the disposable lab only:

```console
$ grep ERROR service.log > errors.txt
$ grep -c ERROR service.log > count.txt
$ cat errors.txt
2026-03-01 08:02:44 ERROR database connection timed out
2026-03-01 08:15:32 ERROR disk quota exceeded for user guest
2026-03-01 08:20:45 ERROR cache miss storm detected
$ cat count.txt
3
```

A version that uses a pipe:

```console
$ grep ERROR service.log | tee errors.txt | wc -l > count.txt
$ cat count.txt
3
```

Here `tee` copies its input into `errors.txt` and also passes it on to
`wc -l`. If your system pads the number from `wc -l` with spaces, use the
`grep -c` form; the trainer compares the whole file.

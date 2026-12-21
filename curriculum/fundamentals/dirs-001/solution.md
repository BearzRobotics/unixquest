# Solution

In the disposable lab only:

```console
$ mkdir -p reports/2026
$ rmdir old-reports
$ mkdir -m 700 private
$ chmod 750 shared
$ ls -ld private shared | cut -c 1-10
drwx------
drwxr-x---
$ ls -1 reports
2026
$ cat shared/readme.txt
Team notes.
```

Making `private` in two steps, `mkdir private` and then `chmod 700 private`, gives
the same folder and is accepted. `rm -r old-reports` would also remove it, but
`rm -r` removes everything below a folder without asking, so `rmdir`, which
refuses a folder that is not empty, is the safer habit.

The trainer looks at the folders' modes and at the files that exist. It does not
care which commands you used.

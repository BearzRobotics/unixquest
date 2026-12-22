# Solution

In the disposable lab only:

```console
$ grep -rl job=nightly server
server/var/spool/backup/run-0420.log
$ mv server/var/spool/backup/run-0420.log server/var/log/nightly.log
$ cat server/var/log/nightly.log
job=nightly start
job=nightly status=FAILED reason=disk quota
```

You could also use `find server -name '*.log' -exec grep -l job=nightly {} +` to find the file.

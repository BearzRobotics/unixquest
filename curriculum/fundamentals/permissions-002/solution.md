# Solution

In the disposable lab only:

```sh
chmod 755 run.sh
chmod 664 shared.txt
chmod 600 private.key
chmod 640 report.txt
ls -l
```

A symbolic solution works too, because each file starts from a known mode:

```sh
chmod a+x run.sh
chmod o-w shared.txt
chmod go-r private.key
chmod o-r report.txt
```

Expected permission fields: `-rwxr-xr-x`, `-rw-rw-r--`, `-rw-------`,
`-rw-r-----`. Owner, size and dates vary.

# Solution

In the disposable lab only:

```console
$ grep '^ERROR' server.log > errors.txt
$ grep '\.conf$' files.txt > configs.txt
$ grep '^[A-Z][A-Z][0-9]$' codes.txt > valid.txt
$ sed 's/  */ /g' spaced.txt > clean.txt
$ cat valid.txt
AB1
XY9
MN0
```

In `'  *'` the first space must be there and the second may repeat or be absent.
`[[:upper:]]` and `[[:digit:]]` also work in place of `[A-Z]` and `[0-9]`.

# Solution

In the disposable lab only:

```console
$ ln -s releases/v2 latest
$ ln -s docs/guide.txt guide
$ cat latest/app.txt > current-app.txt
$ cat current-app.txt
Application version 2
$ readlink latest
releases/v2
$ readlink guide
docs/guide.txt
```

`readlink NAME` prints the text stored in a link, which is exactly what the
trainer compares. The link must say `releases/v2`, not a longer or absolute path
such as `/work/releases/v2`, even though that would also lead to the folder in
this lab: a link written with a path that only exists on one computer breaks when
it is moved.

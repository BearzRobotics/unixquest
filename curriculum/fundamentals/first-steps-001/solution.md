# Solution

In the disposable lab only:

```console
$ echo My first command > first.txt
$ cat first.txt
My first command
```

`echo My first command` prints the three words and a line ending. `>` sends
that output into `first.txt`. `cat` shows the file so you can check it.

Other correct ways exist. For example `printf 'My first command\n' > first.txt`
makes the same file. Adding quotes, as in `echo "My first command"`, also
works, because the shell removes them before `echo` sees the words.

A common mistake is `echo -n`, which leaves out the line ending; the trainer
compares the whole file, so the result would not match.

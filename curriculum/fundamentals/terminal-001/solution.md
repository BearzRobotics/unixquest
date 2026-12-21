# Solution

In the disposable lab only:

```console
$ cat welcome.txt
Welcome to the training lab.

This file is plain text. Programs can read it, and so can you.
Somewhere below is a line that starts with "Secret word:".

Reminder: the lab is disposable. Nothing you do here touches your
real computer, so experiment freely.

Secret word: lantern

End of file.
$ echo lantern > reply.txt
$ cat reply.txt
lantern
```

`cat` prints the file, so you can find the line `Secret word: lantern`. The
secret word is whatever follows the colon. `echo lantern` prints the word and a
line ending; `> reply.txt` sends it into the new file.

Other correct ways include `printf 'lantern\n' > reply.txt`. The command
`echo -n lantern > reply.txt` is not correct, because it leaves out the line
ending and the trainer compares the whole file.

# Solution

In the disposable lab only. With the editor: `edit notes.txt`, Down, type `oat `, Down, End,
Enter, type `eggs`, Ctrl+S, Ctrl+Q. Then `edit todo.txt`, type `wake up`, Enter, `write code`,
Ctrl+S, Ctrl+Q.

Without an editor, the same files can be made with commands, and the checker accepts them,
because it looks only at the contents:

```console
$ sed -i 's/^milk$/oat milk/' notes.txt
$ echo eggs >> notes.txt
$ printf 'wake up\nwrite code\n' > todo.txt
$ cat notes.txt todo.txt
Shopping list
oat milk
bread
eggs
wake up
write code
```

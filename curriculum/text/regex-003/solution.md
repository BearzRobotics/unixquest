# Solution

In the disposable lab only:

```console
$ perl -ne 'print if /\bcat\b/' animals.txt > cats.txt
$ perl -ne 'print "$1\n" if /"(.*?)"/' users.txt > first.txt
$ perl -ne 'print "$&\n" while /\d+(?= USD)/g' prices.txt > usd.txt
$ perl -ne 'print if /\b(\w+) \1\b/' draft.txt > doubled.txt
$ cat usd.txt
3
25
4
```

`"([^"]*)"` also works for the second task, and is the better habit when the
closing mark is a single character.

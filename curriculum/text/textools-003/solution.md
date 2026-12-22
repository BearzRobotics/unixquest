# Solution

In the disposable lab only:

```console
$ sed 's/cat/fox/' story.txt > first.txt
$ sed 's/cat/fox/g' story.txt > all.txt
$ sed '/dog/d' story.txt > nodog.txt
$ sed -n 2,3p story.txt > middle.txt
$ cp story.txt edit.txt
$ sed -i 's/mat/rug/' edit.txt
$ cat first.txt all.txt nodog.txt middle.txt edit.txt
The fox sat on the mat.
The fox saw a cat.
A dog saw the fox.
The fox sat on the mat.
The fox saw a fox.
A dog saw the fox.
The cat sat on the mat.
The cat saw a cat.
The cat saw a cat.
A dog saw the cat.
The cat sat on the rug.
The cat saw a cat.
A dog saw the cat.
```

Other correct ways exist. For example, `grep -v dog story.txt > nodog.txt` gives the same
file as the `d` command, and `head -n 3 story.txt | tail -n 2 > middle.txt` the same as
`-n 2,3p`. The checker only looks at what each file contains.

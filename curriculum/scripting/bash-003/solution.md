# Solution

In the disposable lab only:

```text
$ cat > hasword.sh <<'DONE'
#!/usr/bin/env bash
if [ "$#" -ne 2 ]; then
  echo "usage: hasword WORD FILE" >&2
  exit 2
fi
word=$1
target=$2
grep -q -F -- "$word" "$target" 2> /dev/null
st=$?
if [ "$st" -eq 0 ]; then
  echo "found"
elif [ "$st" -eq 1 ]; then
  echo "not found"
  exit 1
else
  echo "cannot search $target"
  exit 3
fi
DONE
```

A tested one-line form, and some runs:

```console
$ printf '%s\n' 'if [ "$#" -ne 2 ]; then echo "usage: hasword WORD FILE" >&2; exit 2; fi' 'word=$1; target=$2' 'grep -q -F -- "$word" "$target" 2> /dev/null' 'st=$?' 'if [ "$st" -eq 0 ]; then echo found; elif [ "$st" -eq 1 ]; then echo "not found"; exit 1; else echo "cannot search $target"; exit 3; fi' > hasword.sh
$ bash hasword.sh apple notes.txt
found
$ bash hasword.sh kiwi notes.txt; echo $?
not found
1
$ bash hasword.sh apple nope.txt; echo $?
cannot search nope.txt
3
$ bash hasword.sh 2> /dev/null; echo $?
2
```

The trainer does not read your code. It runs the script with a list of arguments and
compares the output and the exit status exactly. Any script that behaves the same way
passes.

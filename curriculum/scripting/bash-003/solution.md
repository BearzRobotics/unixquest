# Solution

In the disposable lab only:

```text
cat > hasword.sh <<'DONE'
if [ "$#" -ne 2 ]; then
  echo "usage: hasword WORD FILE" >&2
  exit 2
fi
word=$1
target=$2
grep -q -F -- "$word" "$target" 2> /dev/null
st=$?
if [ "$st" -eq 0 ]; then
  echo found
elif [ "$st" -eq 1 ]; then
  echo "not found"
  exit 1
else
  echo "cannot search $target"
  exit 3
fi
DONE
```

```console
$ bash hasword.sh apple notes.txt
found
$ bash hasword.sh kiwi notes.txt
not found
$ echo $?
1
$ bash hasword.sh apple nope.txt
cannot search nope.txt
$ echo $?
3
$ bash hasword.sh 2> /dev/null
$ echo $?
2
```

The trainer does not read your code. It runs the script with a list of arguments and
compares the output and the exit status exactly. Any script that behaves the same way
passes.

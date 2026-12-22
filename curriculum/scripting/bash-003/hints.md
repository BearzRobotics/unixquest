# Hints

1. Start with `if [ "$#" -ne 2 ]; then ... fi`. In it, `echo "usage: hasword WORD FILE" >&2`
   and `exit 2`.
2. Give the arguments names so the rest reads clearly: `word=$1` and `target=$2`.
3. `grep -q -F -- "$word" "$target" 2> /dev/null` runs the search. On the very next line,
   `st=$?` saves its status.
4. `grep` ends with 0 (found), 1 (not found) or 2 (a problem such as an unreadable file).
5. `if [ "$st" -eq 0 ]; then ... elif [ "$st" -eq 1 ]; then ... else ... fi` handles the three.
6. In the branches that need a failing status, call `exit 1` or `exit 3` after the
   `echo`. Success needs no `exit`.
7. Test each way out: `bash hasword.sh apple notes.txt`, `... kiwi notes.txt`,
   `... apple nope.txt`, and no arguments. Show the status with `echo $?`.

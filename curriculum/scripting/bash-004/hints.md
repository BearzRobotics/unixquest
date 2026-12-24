# Hints

1. Check the number of arguments first with `[ "$#" -ne 1 ]`, as in the last lesson.
   Then `p=$1`.
2. Use this:
   ```bash
   if [ ! -e "$p" ]; then
     echo "$p: missing"
     exit 1
   fi
   ```
   Handles a missing path.
3. Use this:
   ```bash
   if [ -d "$p" ]; then
     ...
   else
     ...
   fi
   ```
   Separates folders from files.
4. For a folder: `n=$(ls -A -- "$p" | wc -l)`; zero means "empty folder".
5. For a file: `size=$(wc -c < "$p")` and `name=${p##*/}`.
6. Order matters: an empty file is "empty file" even if its name starts with a dot. Test the size
   first, then whether it is hidden with `[[ $name == .* ]]`.
7. Test every row of the table. `bash describe.sh notes.txt`, `... empty.txt`, `... docs`,
   `... empty-dir`, `... .secret`, `... .nothing`, `... nothing`, and no arguments.

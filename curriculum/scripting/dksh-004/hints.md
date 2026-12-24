# Hints

1. Check the number of arguments first, with `printErr` and `exit(2)`, as in the
   last lesson. Then `var p = args[0]`.
2. `var kind = path.type(p)`. If it is `null`, print `"${p}: missing\n"` and
   `exit(1)`.
3. Use this:
   ```dksh
   if (kind == "dir") {
     ...
   }
   ```
   Handles folders. `len(file.list(p))` is how many
   items are inside. Zero items is the "empty folder" line.
4. Everything else is a file. Get its size with `path.stat(p).size`.
5. The order matters: an empty file is "empty file" even if its name starts with a
   dot. Test the size first, then whether it is hidden.
6. `text.startsWith(path.base(p), ".")` is true for names that begin with a dot.
7. Test every row of the table. `dksh describe.dksh notes.txt`, `... empty.txt`,
   `... docs`, `... empty-dir`, `... .secret`, `... nothing`, and no arguments.

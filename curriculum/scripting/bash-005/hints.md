# Hints

Hints 1 to 5 are for `countdown.sh`; hints 6 to 12 are for `sizes.sh`.

1. Check the argument count:
   ```bash
   if [ "$#" -ne 1 ]; then
     echo "usage: countdown N" >&2
     exit 2
   fi
   ```
2. `n=$1`.
3. Use this:
   ```bash
   while [ "$n" -gt 0 ]; do
     ...
   done
   ```
   Repeats while the number is above zero.
4. Inside, `echo "$n"` and then `n=$((n - 1))`.
5. After the loop, `echo liftoff`. For 0 the loop does not run at all, which is right.
6. For `sizes.sh`, do the same argument check, with `usage: sizes DIR`.
7. Use this:
   ```bash
   if [ ! -d "$dir" ]; then
     echo "$dir: not a folder"
     exit 1
   fi
   ```
8. `shopt -s dotglob nullglob` before the loop, and `total=0`, `count=0`.
9. Use this:
   ```bash
   for p in "$dir"/*; do
     ...
   done
   ```
   Skip folders with `[ -f "$p" ] || continue`.
10. `size=$(wc -c < "$p")`, print `"${p##*/}: $size"`.
11. Then `total=$((total + size))` and `count=$((count + 1))`.
12. After the loop: `echo "total: $total bytes in $count files"`.

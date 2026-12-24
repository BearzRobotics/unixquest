# Hints

1. First, the empty case:
   ```bash
   if [ "$#" -eq 0 ]; then
     echo "usage: convert CELSIUS..." >&2
     exit 2
   fi
   ```
   Put the functions above it, or below; they must exist before the first call runs.
2. Use this:
   ```bash
   toF() {
     echo $(( $1 * 9 / 5 + 32 ))
   }
   ```
   Try it: `toF 100` should print 212.
3. In the main part:
   ```bash
   for c in "$@"; do
     echo "${c}C = $(toF "$c")F"
   done
   ```
4. Use this:
   ```bash
   maxOf() {
     local best=$1 x
     for x in "$@"; do
       ...
     done
     echo "$best"
   }
   ```
   Replace `best` when
   `[ "$x" -gt "$best" ]`. `minOf` is the same with `-lt`.
5. Finish with `echo "hottest: $(maxOf "$@")C"` and the matching `coldest` line.
6. Test: `bash convert.sh 20`, `bash convert.sh 0 100 -40`, `bash convert.sh 37 21 -7`.

# Hints

1. First, the empty case: `if [ "$#" -eq 0 ]; then echo "usage: convert CELSIUS..." >&2; exit 2; fi`.
   Put the functions above it, or below; they must exist before the first call runs.
2. `toF() { echo $(( $1 * 9 / 5 + 32 )); }`. Try it: `toF 100` should print 212.
3. In the main part: `for c in "$@"; do echo "${c}C = $(toF "$c")F"; done`.
4. `maxOf() { local best=$1 x; for x in "$@"; do ... done; echo "$best"; }`; replace `best` when
   `[ "$x" -gt "$best" ]`. `minOf` is the same with `-lt`.
5. Finish with `echo "hottest: $(maxOf "$@")C"` and the matching `coldest` line.
6. Test: `bash convert.sh 20`, `bash convert.sh 0 100 -40`, `bash convert.sh 37 21 -7`.

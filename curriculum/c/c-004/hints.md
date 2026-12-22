# Hints

1. The normal build is `clang -o hello-dyn hello.c`. For the static one add the `-static` option.
2. `readelf -d hello-dyn | awk '/NEEDED/ { n++ } END { print n + 0 }'` prints how many libraries it needs. Send it to a file with `>`.
3. Do the same for `hello-static`. A static program has no libraries to load, so the number is small.
4. `ls -l hello-dyn hello-static` shows the sizes. The bigger file holds more code.
5. `./hello-dyn > both.txt` starts the file; `./hello-static >> both.txt` adds to it.

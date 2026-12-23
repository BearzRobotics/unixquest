# Hints

1. Copy the inline assembly template from the lesson into `syscall3`. Declare `long ret;` first and `return ret;` last.
2. The instruction is `"syscall"`. Output `"=a"(ret)`. Inputs `"a"(number), "D"(a), "S"(b), "d"(c)`. Clobbers `"rcx", "r11", "memory"`.
3. Build with `clang -nostdlib -static -o raw raw.c`.
4. The program exits with status 7 on purpose; add `|| true` after `./raw` so your shell carries on.
5. `readelf -d raw | awk '/NEEDED/ { n++ } END { print n + 0 }' > needed.txt` should write 0.

# Hints

1. `clang --target=aarch64-linux-gnu -c -o arm.o t.c` and `clang --target=riscv64-unknown-elf -c -o rv.o t.c`.
2. `readelf -h arm.o | awk '/Machine:/ { print $NF }' > arm.txt`, and the same for `rv.o`.
3. `clang --target=aarch64-linux-gnu -dM -E -x c /dev/null | awk '/__SIZEOF_POINTER__/ { print $3 }' > ptr64.txt`.
4. For 32-bit ARM use `--target=armv7a-linux-gnueabihf` in the same command, and write `ptr32.txt`.

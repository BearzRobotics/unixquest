# Hints

1. Declare `char buf[4096]; ssize_t n;` at the top of `main`.
2. `write(2, text, length)` writes to standard error. For a string literal you can count the length by hand, or use `strlen`.
3. Use this:
   ```c
   int fd = open(argv[1], O_RDONLY);
   if (fd < 0) {
     ...
   }
   ```
   That tests for failure.
4. Use this:
   ```c
   while ((n = read(fd, buf, sizeof buf)) > 0) {
     write(1, buf, (size_t)n);
   }
   ```
5. Run `./mycat tiny.txt > result.txt` and `./mycat nope.txt 2> error.txt || true`.

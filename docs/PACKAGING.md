# Packaging unixquest

What a package (for example a dkbuild recipe) needs to install. unixquest is DKSH
scripts and lesson files: nothing is compiled, and no dependency can be found by
scanning binaries, so all of them must be listed as runtime dependencies.

## Install layout

Keep `bin/`, `src/` and `curriculum/` together. **Do not symlink the launcher into
`/usr/bin`**: it finds `src/` relative to the path it was started by, and a symlink
fails with "cannot find module". Install a wrapper instead. From the unpacked release:

```sh
install -dm755 "$pkgdir/usr/share/unixquest" "$pkgdir/usr/bin"
cp -r bin src curriculum "$pkgdir/usr/share/unixquest/"
printf '#!/bin/sh\nexec /usr/share/unixquest/bin/unixquest "$@"\n' > "$pkgdir/usr/bin/unixquest"
chmod 755 "$pkgdir/usr/bin/unixquest"
install -Dm644 LICENSE "$pkgdir/usr/share/licenses/unixquest/LICENSE"
install -Dm644 docs/manpages/unixquest.md "$pkgdir/usr/share/man/man1/unixquest.1.md"
```

The licence is GPL-2.0-only.

## Runtime dependencies (FenrirOS package names)

```toml
rundeps = [
    # the application and its sandbox
    "dksh", "bubblewrap", "bash", "dash", "coreutils", "util-linux",
    # shell and text lessons
    "gawk", "sed", "grep", "findutils", "file", "less", "dkman", "man-pages",
    "msedit", "nano", "vim",
    # C, Make and systems lessons
    "llvm", "llvm-clang", "llvm-lld", "lldb", "gdb", "make", "strace",
    "musl-devel", "musl-static", "musl-utils",
]
```

`dksh` must be 0.16.0-alpha.6 or newer (apk version `0.16.0_alpha6`).
`bubblewrap` must be 0.8.0 or newer.

| Package | Programs or files used | Used for |
| --- | --- | --- |
| dksh | `dksh` | runs the application; lab shell |
| bubblewrap | `bwrap` | every practice lab |
| bash | `bash` | lab shell and Bash lessons |
| dash | `sh` | limit wrapper, lab id generation |
| coreutils | `timeout` `stty` `env` `test` `true` `cat` `readlink` `chmod` `mkdir` `rm` `rmdir` `od` `head` `tr`, plus `ls` `cp` `mv` `ln` `cut` `sort` `uniq` `wc` `tail` `tee` `touch` `echo` `printf` `seq` `false` | the application and the lessons |
| util-linux | `unshare` | sandbox self-test |
| gawk, sed, grep, findutils | `awk` `sed` `grep` `find` `xargs` | lessons |
| file, less | `file` `less` | lessons |
| dkman, man-pages | `man` and pages | further reading |
| msedit, nano, vim | `edit` `nano` `vim` | editing files in labs |
| llvm-clang | `clang` `cc` | C lessons |
| llvm-lld | `ld.lld` `ld` | linking, bare-metal lesson |
| llvm | `nm` `readelf` `size` `objdump` `ar` | inspecting object files |
| lldb, gdb | `lldb` `gdb` | debugging lesson |
| make | `make` | Make lessons |
| strace | `strace` | system call lessons |
| musl-devel, musl-static | C headers, start files, `libc.a` | compiling; `clang -static` |
| musl-utils | `ldd` | linking lesson |

Optional: `qemu-system-riscv` (`qemu-system-riscv64`) for the last, optional step of
lesson bare-001.

Not needed at run time: `script` and `pgrep` (only the terminal tests use them).

## Not verified

No unixquest package has been built or installed from this list. The wrapper layout
was tried from a temporary directory on Ubuntu. The package names were read from the
dkbuild recipes; the lessons have not been run end to end on FenrirOS.

## Other distributions

The same programs are needed; package names differ. `unixquest doctor` checks what
the sandbox itself needs.

# Hints

1. A script is a text file. Make it with an editor (`nano greet.sh`; save with Ctrl-O and
   leave with Ctrl-X) or with `printf 'LINE1\nLINE2\n' > greet.sh`.
2. Line 1 is `#!/usr/bin/env bash`. Line 2 can be `echo "Hello, world!"`.
3. The first argument arrives in `$1`. The text `${1:-world}` means "`$1`, or `world` if
   there is none".
4. Put the value in double quotes: `echo "Hello, ${1:-world}!"`.
5. `chmod +x greet.sh` makes it executable. Check with `ls -l greet.sh`.
6. Try `./greet.sh`, `./greet.sh Ada` and `./greet.sh 'Grace Hopper'`, and
   `bash -n greet.sh` to check the syntax.

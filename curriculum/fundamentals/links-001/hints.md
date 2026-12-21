# Hints

1. `ls -R releases docs` shows what exists. The link text you will write is
   the path to the thing you point at.
2. The command is `ln -s TARGET LINKNAME`: the target (what you point at) comes
   first and the new link's name comes second.
3. `ln -s releases/v2 latest` makes `latest` point to the folder `releases/v2`.
   Use `ls -l latest` to see `latest -> releases/v2`.
4. Do the same for the file: `ln -s docs/guide.txt guide`.
5. A link behaves like what it points at. `cat latest/app.txt` reads
   `releases/v2/app.txt`. Save it with `cat latest/app.txt > current-app.txt`.

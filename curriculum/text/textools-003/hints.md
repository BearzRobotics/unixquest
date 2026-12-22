# Hints

1. The basic form is `sed 's/old/new/' file`. Try it on `story.txt` and look at the screen
   before saving anything.
2. For `first.txt`, `sed 's/cat/fox/' story.txt > first.txt`. By default only the first
   match on each line changes.
3. For `all.txt` add the `g` flag after the last slash: `s/cat/fox/g`.
4. `sed '/dog/d' story.txt > nodog.txt` deletes the lines that match.
5. `sed -n 2,3p story.txt > middle.txt` prints lines 2 to 3 only.
6. For the in-place edit: `cp story.txt edit.txt`, then `sed -i 's/mat/rug/' edit.txt`.
7. Check every file with `cat`, and check that `story.txt` still says `cat` three times.

# Hints

1. Run `cat votes.txt`. Notice the same colour appears several times, in no
   particular order.
2. `sort votes.txt` prints the lines in alphabetical order. Add `> sorted.txt`
   to save them.
3. `uniq` removes repeated lines only when they are next to each other. Sort
   first with a pipe: `sort votes.txt | uniq`. Then add `> colours.txt`.
4. To count lines, pipe into `wc -l`. Count the list of different colours, not
   the original. Add `> count.txt` to save it.
5. Run `cat sorted.txt colours.txt count.txt` and compare with the objectives.

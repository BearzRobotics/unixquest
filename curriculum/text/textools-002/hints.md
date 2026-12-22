# Hints

1. `tail -n +2 sales.csv` prints the file without its first line.
2. `cut -d, -f2` keeps the second comma-separated field. Put it after `tail`, with a pipe.
3. `sort -u` sorts and removes repeats at the same time.
4. For capital letters, add `| tr a-z A-Z` at the end of the regions pipeline.
5. The top three: `tail -n +2 sales.csv | sort -t, -k3 -n -r | head -n 3`.
6. For apples: `grep apples sales.csv | cut -d, -f1,3`.
7. For the count: `tail -n +2 sales.csv | wc -l`.
8. Finish each with `> name.txt`, then look with `cat name.txt`.

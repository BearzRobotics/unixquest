# Columns: cut, tr and sorting by a field

## What you will learn

- How to pick one or more **columns** out of lines of text with `cut`.
- How to change or delete single characters with `tr`, for example to make capital
  letters.
- How to sort by a column, as numbers, with `sort -t, -k3 -n`.
- How to skip a **header** line with `tail -n +2`, and how to build longer pipelines
  from small tools.

## Before you start

Finish "Sort, unique and count". You should be comfortable with `sort`, `uniq`, `wc -l`,
`|` and `>`.

## Words you will meet

- **Field** (also column): one piece of a line, separated from the others by a
  **delimiter** such as a comma or a tab.
- **Delimiter**: the character that separates fields. In a CSV file it is a comma.
- **Header**: a first line that names the columns instead of holding data.
- **Numeric sort**: sorting by the value of numbers, so that 9 comes before 12. Plain
  alphabetical sorting puts `12` before `9`, because `1` comes before `9`.
- **Pipeline**: commands joined with `|`, each one passing its output to the next.

## Background

Much real data looks like a table in a text file. `sales.csv` is one:

```text
region,item,qty
north,apples,12
south,pears,7
...
```

Each line is a row, and the commas cut it into three fields. A few small tools work on
such tables, and because each does one thing, you chain them:

```text
sales.csv --> tail -n +2 --> cut -d, -f2 --> sort -u --> items.txt
              skip header    keep column 2    tidy
```

Screen-reader description: the file goes through four steps. First the header line is
dropped. Then only the second column is kept. Then the values are sorted with
duplicates removed. The result is written to a file.

| Tool | Does |
|---|---|
| `cut -d, -f2 FILE` | keep field 2, with comma as delimiter. `-f1,3` keeps two fields; `-f2-` means field 2 to the end |
| `tail -n +2 FILE` | print from line 2 to the end, which skips a header |
| `tr a-z A-Z` | replace each lowercase letter with its capital. It reads standard input only |
| `sort -t, -k3 -n -r` | sort by field 3 (`-k3`), comma delimiter (`-t,`), as numbers (`-n`), biggest first (`-r`) |
| `grep WORD FILE` | keep only the lines that contain the word |

## Walkthrough

The lab has `sales.csv`. Use `cat sales.csv` to see all seven lines.

**Step 1.** `cut` keeps columns. `-d,` says the delimiter is a comma, and `-f2` picks field 2:

```console
$ cut -d, -f2 sales.csv
item
apples
pears
apples
pears
plums
apples
```

**Step 2.** The first line is the header. `tail -n +2` starts printing from line 2:

```console
$ tail -n +2 sales.csv | cut -d, -f2
apples
pears
apples
pears
plums
apples
```

**Step 3.** Sort and remove repeats. `sort -u` does both in one step, and it is what you
used `sort | uniq` for:

```console
$ tail -n +2 sales.csv | cut -d, -f2 | sort -u
apples
pears
plums
```

**Step 4.** `tr a-z A-Z` changes every lowercase letter to a capital. It reads from a pipe,
not from a file name:

```console
$ echo "quiet please" | tr a-z A-Z
QUIET PLEASE
```

**Step 5.** Two fields at once. `-f1,3` keeps fields 1 and 3 and keeps the delimiter between them.
`grep` first picks the rows:

```console
$ grep apples sales.csv | cut -d, -f1,3
north,12
east,5
south,3
```

**Step 6.** Sort by a column as numbers. `-t,` sets the delimiter, `-k3` names the field, `-n`
means numeric and `-r` reverses (biggest first). Compare with plain `sort`, which would
treat `9` as bigger than `12`:

```console
$ tail -n +2 sales.csv | sort -t, -k3 -n -r
west,plums,20
north,apples,12
north,pears,9
south,pears,7
east,apples,5
south,apples,3
$ tail -n +2 sales.csv | cut -d, -f3 | sort | tail -n 1
9
```

**Step 7.** Take just the first lines with `head`. Combine it with the sort to get "the top N":

```console
$ tail -n +2 sales.csv | sort -t, -k3 -n -r | head -n 2
west,plums,20
north,apples,12
```

**Step 8.** Count rows. `wc -l` counts lines. Skip the header first:

```console
$ tail -n +2 sales.csv | wc -l
6
```

## Your task

The file `sales.csv` is in the lab's top folder. Using only the tools above, create these
files. Each one is exactly the output of a short pipeline; nothing is typed by hand.

1. `items.txt`: the different items, each once, in alphabetical order. No header.
2. `regions.txt`: the different regions in alphabetical order, in CAPITAL LETTERS.
   No header.
3. `top3.txt`: the three rows with the biggest quantity, biggest first, every column
   unchanged. No header.
4. `apples.txt`: for each apples row, in file order, the region and the quantity, as
   `region,qty`.
5. `count.txt`: how many data rows there are, not counting the header.

Check each file with `cat` before you validate. The checker compares each file exactly,
including the final line break.

## If something goes wrong

- **The word `item` or `region` is in your file.** You forgot to skip the header with
  `tail -n +2`.
- **The order is odd (9 after 12).** Add `-n` to sort numerically.
- **The biggest comes last.** Add `-r` to reverse.
- **`tr` says "extra operand".** `tr` does not take a file name. Feed it with a pipe or
  `<`: `tr a-z A-Z < file`.
- **`cut` prints the whole line.** The delimiter is missing (`-d,`), so there is no
  comma to cut at: `cut` prints lines without the delimiter in full.
- **`count.txt` holds 7.** The header was counted.
- **The files are empty.** A `>` with nothing before it: check that a pipe feeds the
  `>`, and that you ran `cat` on the right file.
- **Start again.** `rm items.txt` and redo it, or reset the lab; completed lessons are kept.

## How to know it worked

`cat top3.txt` shows `west,plums,20`, `north,apples,12`, `north,pears,9`. `cat count.txt`
shows `6`.

## Going further

`cut -c1-4` keeps characters 1 to 4 instead of fields. `tr -d ','` deletes characters,
and `tr -s ' '` squeezes runs of spaces into one. For summing a column or more advanced
tables, the program `awk` is the next step. These tools are the same in Bash and DKSH
because they are separate programs. GNU and BusyBox versions differ in rare options, so
this lesson sticks to the common ones.

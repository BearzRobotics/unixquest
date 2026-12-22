# Columns with awk: sums, tests and totals

## What you will learn

- What `awk` is and how it reads a file: one line at a time, split into fields.
- How to print chosen fields, test them, and skip the header line.
- How to add numbers up with a variable and an `END` block.
- How to keep a total for each different value with an associative array (a table of
  names and numbers).
- A common trap: awk compares text and numbers differently.

## Before you start

Finish "Columns: cut, tr and sorting by a field" and "Chaining tools: pipelines, tee and
xargs". You need `cut -d, -f`, `sort`, `|` and `>`.

## Words you will meet

- **awk**: a small programming language built for text in columns. Its programs are
  written between single quotes.
- **Field**: one column of a line. `$1` is the first, `$2` the second, `$NF` the last and `$0`
  the whole line.
- **Pattern and action**: awk runs `pattern { action }` for each line. With no pattern the
  action runs for every line; with no action a matching line is printed.
- **NR**: the number of the line being read (1 for the first).
- **BEGIN and END**: blocks that run once, before the first line and after the last.
- **Array**: a table where a name (a key) points to a value.

## Background

`cut` can pick columns. `awk` can pick columns *and* calculate, compare and total them. The
shape of a program:

```text
awk -F, 'NR > 1 && $3 >= 10 { print $1 }' sales.csv
      |  |                    |
      |  |                    +-- action: what to do (print the first field)
      |  +------------------------ pattern: which lines (not the header, qty at least 10)
      +--------------------------- -F, makes the comma the field separator
```

Screen-reader description: `-F,` tells awk that fields are separated by commas. The program
in quotes says: for every line after the first whose third field is 10 or more, print the
first field.

There are several awks (GNU awk, mawk, the BusyBox awk). This lesson uses only features that
all of them share (the POSIX ones). Variables start at 0 or empty, so you do not declare them.

## Walkthrough

The lab has `sales.csv`:

```console
$ cat sales.csv
region,item,qty
north,apples,12
south,pears,7
east,apples,5
north,pears,9
west,plums,20
south,apples,3
```

**Step 1.** Print one field. `NR>1` means "not the first line", which skips the header:

```console
$ awk -F, 'NR>1 { print $2 }' sales.csv
apples
pears
apples
pears
plums
apples
```

**Step 2.** Print several fields, with your own text between them:

```console
$ awk -F, 'NR>1 { print $1 ": " $3 }' sales.csv
north: 12
south: 7
east: 5
north: 9
west: 20
south: 3
```

**Step 3.** Add up a column. `s += $3` adds the field to the variable `s` for every line.
After the last line, `END` prints it:

```console
$ awk -F, 'NR>1 { s += $3 } END { print s }' sales.csv
56
```

**Step 4.** Test a value. Here is the trap: the header's `qty` is *text*, and awk compares
text with a number as text, in which `qty` comes after `10`. So the header passes the test
unless you leave it out:

```console
$ awk -F, '$3 >= 10 { print $1 }' sales.csv
region
north
west
$ awk -F, 'NR>1 && $3 >= 10 { print $1 }' sales.csv
north
west
```

**Step 5.** Count matching lines. `$2 == "apples"` compares text; the count variable starts at
0. Printing `n + 0` shows `0` instead of an empty line when nothing matched:

```console
$ awk -F, '$2 == "apples" { n++ } END { print n + 0 }' sales.csv
3
```

**Step 6.** One total per item, with an array. `t[$2] += $3` keeps a separate sum for each
different item. A loop in `END` prints them, but awk gives **no order** for that loop, so
pipe the result into `sort`:

```console
$ awk -F, 'NR>1 { t[$2] += $3 } END { for (k in t) print k, t[k] }' sales.csv | sort
apples 20
pears 16
plums 20
```

## Your task

Using `sales.csv`, make these files in the lab's top folder:

1. `total.txt`: the total of the `qty` column, in one line.
2. `big.txt`: the regions of the rows whose `qty` is 10 or more, one per line, in file order.
   The header must not appear.
3. `labels.txt`: for every data row, a line such as `north: 12` (region, a colon and a space,
   and qty).
4. `apples.txt`: how many rows are about apples.
5. `items.txt`: the total `qty` for each item, as `item total` on each line, sorted by item.

Check each file with `cat`.

## If something goes wrong

- **`awk: command not found`.** This computer does not have awk. Use `cut`, `sort` and `uniq`
  where you can.
- **A syntax error.** Check the braces `{ }` and that the whole program is inside one pair of
  single quotes.
- **`big.txt` starts with `region`.** The header passed the test; add `NR>1 &&`.
- **The fields are not split.** The default separator is white space. For commas give `-F,`.
- **The total is wrong or empty.** Do not forget `END`: without it the `print` runs once for
  every line.
- **The totals come out in a strange order.** That is normal for `for (k in t)`; add `| sort`.
- **A `$` is replaced by the shell.** Use single quotes around the program, not double quotes.

## How to know it worked

`cat total.txt` shows `56`, `cat big.txt` shows `north` and `west`, and `cat items.txt`
shows three lines.

## Going further

`awk` can use `printf` for exact formats (`printf "%s has %d\n", $1, $3`), `length`, `substr`,
and `-v name=value` to pass a value in. When an awk program gets long, put it in a file and run
it with `awk -f prog.awk file`. For bigger jobs, a real script in DKSH or Bash is easier to read.

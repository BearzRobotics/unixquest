# A menu for your script: the ui library

## What you will learn

- What the `ui` library is, and that one program works on a full-screen terminal, on a
  plain terminal and in a pipe.
- How to show a menu with `ui.menu` and a yes/no question with `ui.confirm`, and what
  they give back.
- How to ask for a line with `ui.input` and show long text with `ui.view`.
- How to keep a menu on screen with a loop, and how to leave it.
- How a TUI program can still be tested without a terminal.

## Before you start

Finish "Finding and fixing bugs". You need `while`, `if`/`else`, lists, `break` and
`print`.

## Words you will meet

- **TUI** (text user interface): a program that draws menus and boxes inside a
  terminal window, with arrow keys and Enter, instead of plain lines of text.
- **Widget**: a ready-made piece of interface: a menu, a question, an input box.
- **Level**: how much the terminal can do. `graphics` and `screen` mean full-screen
  drawing; `text` means plain lines, as in a pipe or an old terminal.
- **Return value**: what `ui.menu` hands back when you choose: the *number* of the
  item, counting from 0, or `null` if there was no choice.
- **Fallback**: the simpler way a widget works when full-screen is not possible.

## Background

DKSH ships with a toolkit called `ui`. It is the one this very program uses for its
own menus. Each call works at every level:

```text
ui.menu(["start", "stop"], {title: "Service"})

on a full-screen terminal          without one (a pipe, or a plain terminal)
+-- Service --------+              Service
| > start           |              1) start
|   stop            |              2) stop
+-------------------+              Choose [1]:
 arrows move, Enter chooses        type 2 or "st"
 Enter chooses
```

Screen-reader description: on a full-screen terminal the menu is a box with a
highlighted line that you move with the arrows. When there is no screen, the same menu
is printed as a numbered list, and the program reads your choice from standard input.

That is why you can *test* a TUI program: feed it answers in a pipe, and compare what
it prints.

## Walkthrough

In the lab, the commands below read their answers from a pipe, so you see the plain
text level. Run the same scripts without the pipe, in the lab's terminal, and you
will see them full-screen.

**Step 1.** `ui.menu(items, {title})` returns the *position* of the item chosen, counting
from 0. With a pipe, type the number, or the start of a name:

```text
cat > t.dksh <<< 'var i = ui.menu(["start", "stop", "status"], {title: "Service"})
print("${i}\n")'
```

```console
$ printf '2\n' | dksh t.dksh
Service
1) start
2) stop
3) status
Choose [1]: 1
$ printf 'sta\n' | dksh t.dksh 2>&1
Service
1) start
2) stop
3) status
Choose [1]: ui.menu: `sta` is not one of the choices
Choose [1]: 
ui.menu: no input to answer with
null
```

The first run chose item 2, which is position 1. The second shows two things: a name's start must
tell items apart (`sta` fits both `start` and `status`), and when there is nothing left to
read, the menu gives `null` and says so on standard error.

**Step 2.** `ui.confirm(question)` is true for yes and false for no. The default is no:

```text
cat > t.dksh <<< 'if (ui.confirm("Delete everything?")) {
  print("deleted\n")
} else {
  print("kept\n")
}'
```

```console
$ printf 'y\n' | dksh t.dksh
Delete everything? [y/N] deleted
$ printf '\n' | dksh t.dksh
Delete everything? [y/N] kept
```

**Step 3.** `ui.input(prompt)` asks for a line of text. It adds `: ` after your prompt, and gives
`null` when there is no more input:

```text
cat > t.dksh <<< 'var name = ui.input("Your name")
print("Hello, ${name}!\n")'
```

```console
$ printf 'Ada\n' | dksh t.dksh
Your name: Hello, Ada!
```

**Step 4.** `ui.view(text)` shows text a page at a time: scrollable, closed with `q`, on a
screen. In a pipe it just prints it:

```console
$ echo 'ui.view("line one\nline two\n")' > t.dksh
$ dksh t.dksh
line one
line two
```

**Step 5.** A menu normally sits in a loop so that the program comes back to it after each
action. `break` leaves the loop. The menu gives `null` when the user presses Escape on
a full-screen terminal or the input ends, so treat `null` as "leave":

```text
while (true) {
  var choice = ui.menu(items, {title: "Main menu"})
  if (choice == null) {
    break
  }
  ...
}
```

**Step 6.** Is there a screen at all? `term.level()` says `graphics`, `screen` or `text`:

```console
$ echo 'print("${term.level()}\n")' > t.dksh
$ dksh t.dksh
text
```

(In the lab's own terminal this prints `screen` or `graphics`; in the pipe-like place a
transcript runs, it is `text`.)

## Your task

Write `launcher.dksh`, a tiny program with one menu. It must:

1. Show a menu with the title `Main menu` and the three items `Say hello`,
   `Count to three` and `Quit`, in that order, using `ui.menu`.
2. `Say hello` prints `Hello!`. `Count to three` prints `1`, `2` and `3`, one per
   line. After either, the menu appears again.
3. `Quit` asks `ui.confirm("Really quit?")`. Yes leaves the menu. No goes back to it.
4. If `ui.menu` gives `null` (no choice, or no more input), leave as well.
5. Leaving always ends by printing `Goodbye`.

The trainer runs your script with no terminal and with prepared answers, so what it
compares is the plain-text version of your menu: the numbered list DKSH prints, your
own lines, and the prompts. That is why the title, the items and the question must be
exactly as above. With the answers `3` and `y` the whole output is:

```text
Main menu
1) Say hello
2) Count to three
3) Quit
Choose [1]: Really quit? [y/N] Goodbye
```

Try it for real in the lab's terminal first: `dksh launcher.dksh` shows the full-screen
menu. Move with the arrows, press Enter, and press Escape to leave.

## If something goes wrong

- **The menu shows items in the wrong order.** The order of your list is the order of the
  menu, and the number you get back is the position in that list.
- **The script never ends in the trainer.** Something loops without a `break`. Leave when
  `choice == null`, and when the user confirms Quit.
- **It leaves too early, or never asks.** The position of Quit is 2. Compare numbers
  (`choice == 2`), not names.
- **"cannot compare null"-style errors.** Check for `null` *before* using the choice as
  a number or an index.
- **The title does not show.** The second argument is a record: `{title: "Main menu"}`.
- **You ran it in the lab terminal and the output looks different from the sample.**
  That is expected: on a screen the menu is drawn in a box. The trainer's text
  version is what is compared.

## How to know it worked

Run `printf '1\n3\ny\n' | dksh launcher.dksh`. It prints the menu, then `Hello!`,
then the menu again, then the question, then `Goodbye`. And `dksh launcher.dksh` in
the lab terminal gives a menu you can move through with the arrows.

## Going further

The same library draws boxes, lists, progress bars and whole screens (`ui.run`), and it has
a mouse mode. DKSH's help (`help ui`) lists every call. This project's own menus
are written with it. Bash has no such toolkit; its scripts use `select` for numbered
menus or call programs like `dialog` or `whiptail`, which need to be installed.

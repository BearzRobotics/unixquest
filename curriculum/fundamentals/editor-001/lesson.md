# Editing text with the edit editor

## What you will learn

- What a text editor is and why you need one in a terminal.
- How to open a file with `edit`, type, save and quit.
- How to undo a mistake, and what happens if you quit without saving.
- How to create a new file by naming it when you start `edit`.

## Before you start

Finish "Files and folders" and "Pipes and redirection". You need `cat`, `ls` and the idea that a
file is just text stored under a name.

## Words you will meet

- **Text editor**: a program for changing the contents of a text file.
- **Terminal editor**: an editor that runs inside the terminal window and is used with the
  keyboard. The mouse often works too.
- **Buffer**: the copy of the file that the editor shows. Your changes live in the buffer
  until you **save** them.
- **Cursor**: the blinking mark that shows where typing will appear.
- **Ctrl+S**: hold the Control key and press S. Written `Ctrl+S` in this lesson.

## Background

`edit` is a small editor that ships with the FenrirOS base system. It is the Microsoft Edit
program, version 2. It looks like the editors of older desktop programs: a menu bar along the
top (File, Edit, View, Help), your text in the middle, and a status line at the bottom that shows
the file name and the cursor's position as `line:column`. Other systems may not have it:
`nano`, `vim` and `vi` do the same job with different keys. If `edit` is missing, the lab
tells you so.

```text
 File  Edit  View  Help
 1 | Shopping list
 2 | milk
 3 | bread
 ...
 [Plain Text] [LF] [UTF-8]  2:5                 [notes.txt]
```

Screen-reader description: the top line is a menu. Below it is the text with line numbers. The last
line shows the kind of file, the cursor position and the file name. Editors redraw the whole
screen, so a screen reader may read them poorly; if that is a problem, use `sed` or
`printf` and `>` to change files, as in the earlier lessons.

The keys you need:

| Keys | What they do |
| --- | --- |
| arrow keys, Home, End | move the cursor |
| type normally | insert text at the cursor |
| Backspace, Delete | delete the character before or after the cursor |
| Ctrl+S | save the file |
| Ctrl+Q | quit (it asks first if you have unsaved changes) |
| Ctrl+Z | undo the last change |
| F10 or Alt+F | open the menu bar, where every command is listed |

These keys were tried with `edit` 2.0.0. If something does not work on your computer, press
F10 and look in the menus: they list the keys that are really in use.

## Walkthrough

The lab has `notes.txt`. Look at it first:

```console
$ cat notes.txt
Shopping list
milk
bread
```

**Step 1.** Open it. The editor takes over the whole terminal:

```text
edit notes.txt
```

**Step 2.** Use the arrow keys to put the cursor just before `milk` (line 2, column 1), and
type `oat `. The line now reads `oat milk`.

**Step 3.** Press Ctrl+Z once. The change is undone. Type `oat ` again.

**Step 4.** Press the Down arrow twice and End to go to the end of `bread`, then press Enter and
type `eggs`.

**Step 5.** Press Ctrl+S to save. Then press Ctrl+Q to quit. You are back at the prompt:

```text
$ cat notes.txt
Shopping list
oat milk
bread
eggs
```

**What if you forget to save?** Ctrl+Q shows a box, "Unsaved Changes: Do you want to save the
changes you made?", with the choices Save, Don't Save and Cancel. Pick one with the arrow keys or the
underlined letter and press Enter. Cancel takes you back to the editor.

**Step 6.** To make a new file, give `edit` a name that does not exist yet. The file is created
when you save:

```text
edit todo.txt
```

Type `wake up`, press Enter, type `write code`, and do not press Enter again: `edit` adds the
final newline itself when it saves (checked with `edit` 2.0.0; an extra Enter gives an empty last line).
Save with Ctrl+S and quit with Ctrl+Q.

## Your task

1. In `notes.txt`, change the line `milk` to `oat milk`, and add a last line `eggs`. The other lines
   stay as they are.
2. Create `todo.txt` with two lines: `wake up` and `write code`. Do not press Enter after the last one.

Check both with `cat` before you validate.

## If something goes wrong

- **The screen looks garbled after quitting.** Type `reset` and press Enter.
- **Your typing does nothing special, or shows odd characters.** You may have pressed Esc or a
  key combination the editor reads differently. Press Esc once and try again.
- **`edit: command not found`.** This computer does not have it. Use another editor you have, such as
  `nano file` (Ctrl+O saves, Ctrl+X quits) or `vim file`, or change the file with `sed`.
- **The file did not change.** You quit with Don't Save, or never saved. Open it again and press
  Ctrl+S.
- **`todo.txt` has an extra empty line.** You pressed Enter after `write code`. Open the file, press
  Backspace once at the empty last line, save and quit.
- **You are stuck in the editor.** Press Ctrl+Q. If asked about saving, choose Don't Save.

## How to know it worked

`cat notes.txt` shows four lines and `cat todo.txt` shows two lines.

## Going further

`nano` and `vim` are found on most systems; learn at least how to save and quit in `vim`
(`:wq` saves and quits, `:q!` quits without saving) because it is sometimes the only editor
you have. `edit` also has Find (Ctrl+F) and Replace (Ctrl+R); look in the Edit menu.

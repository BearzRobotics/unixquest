# Mission: tidy the downloads folder

## Your briefing

The `downloads` folder has grown into a mess and nobody can find anything. Your senior colleague
asks for a quick tidy-up, but with rules, because other people's files are in there too:

- Pictures (`.jpg`) go into a new folder `downloads/pictures`.
- Documents (`.pdf`, `.txt` and `.csv`) go into a new folder `downloads/documents`.
- **Everything else stays exactly where it is**, including the music, the archive and the
  hidden file (a name that starts with a dot).

You decide how. A wildcard such as `*.jpg` saves typing, but think about what else it could match.
Nothing is timed.

## What you will learn

- How to sort files into folders with wildcards.
- How to keep a pattern from matching more than you meant.
- How hidden files behave.

## Words you will meet

- **Wildcard**: a pattern such as `*.jpg` that stands for many names.
- **Hidden file**: a name that starts with a dot; `*` does not match it.

## Walkthrough

A practice example with other names. Suppose a folder `inbox` holds `a.png`, `b.png` and `c.doc`
and you want the pictures in `inbox/img`:

```text
mkdir inbox/img
mv inbox/*.png inbox/img
ls inbox inbox/img
```

`*.png` matches both pictures and nothing else, so `c.doc` stays where it is.

## What you know

- `mkdir NAME` makes a folder. `mv FILES... FOLDER` moves files into a folder.
- `*.jpg` means "every name that ends in `.jpg`". The shell expands it before the command runs.
- A name that starts with a dot is hidden: `ls` does not show it unless you use `ls -a`, and
  `*` does not match it.
- `ls -a downloads` shows everything, hidden files too.

## Your task

1. Create `downloads/pictures` and `downloads/documents`.
2. Move the two photos and the three documents into them.
3. Leave `song.mp3`, `archive.tar` and `.hidden-config` where they are.

## If something goes wrong

- **`mv: target is not a directory`.** The last word must be an existing folder. Create it first.
- **`mv` says a file was not found.** Look at the exact names with `ls -a downloads`.
- **Something moved that should not have.** A pattern matched more than you meant. Reset the lab in
  the menu and use narrower patterns, such as `*.jpg`, `*.pdf`, `*.txt` and `*.csv`.
- **The hidden file is not listed.** Use `ls -a`.

## How to know it worked

`ls -a downloads` shows `pictures`, `documents`, `song.mp3`, `archive.tar` and `.hidden-config`
and nothing else.

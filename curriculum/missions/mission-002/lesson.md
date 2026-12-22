# Mission: permission denied

## Your briefing

Three complaints arrived on the same morning:

1. "`./deploy.sh` says **Permission denied**."
2. "The website shows an error: the server cannot read `index.html`."
3. "Anyone on this computer can read our deploy key!"

All the files are in `site` in your lab. Find out what is wrong with each, and fix it with the
least change that solves the problem. Several ways are correct (numbers such as `755`, or letters
such as `u+x`). Nothing is timed.

## What you will learn

- How to read a permission problem from the symptoms.
- How to choose the right mode for a script, a secret, a page and a folder.
- How to change only what is wrong.

## Words you will meet

- **Mode**: the permissions of a file written as digits (`755`) or letters (`rwxr-xr-x`).
- **Execute**: the permission to run a file as a program, or to enter a folder.
- **Owner**: the user who owns a file and may change its permissions.

## Walkthrough

A practice example with other names. Suppose `shop/run.sh` will not start and `shop/pass.txt`
should be private:

```text
ls -l shop
chmod 755 shop/run.sh
chmod 600 shop/pass.txt
```

`ls -l` shows the current modes, and each `chmod` sets one file to the mode you give.

## What you know

- `ls -l` shows the permission letters of each file; `ls -ld DIR` shows a folder itself.
- A script must have the **execute** permission to be run as `./script`.
- A web server that is not the owner needs **read** permission on a page, and **execute** (to
  enter) and **read** (to list) on the folder that holds it.
- A secret key should be readable and writable by its owner only.
- `chmod MODE FILE` changes permissions. `0644`, `0755` and `0600` are the usual modes.

## Your task

Make these true:

- `site/deploy.sh` is `0755`.
- `site/keys/deploy.key` is `0600`.
- `site/public/index.html` is `0644`.
- `site/public` (the folder) is `0755`.
- Change nothing else: `site/readme.txt` stays `0644`.

## How to investigate

```text
ls -l site
ls -l site/keys
ls -ld site/public
ls -l site/public
```

Compare what you see with the list above. A mode shown as `-rw-r--r--` is `0644`; `-rwx------` is
`0700`.

## If something goes wrong

- **`chmod: cannot access`.** Check the path; the files are below `site`.
- **You changed the folder instead of the file.** `chmod` changes exactly what you name. Name each
  target separately.
- **`chmod -R` changed too much.** It changes everything below a folder, including `readme.txt`.
  Fix the single files by name instead.
- **You are not sure what you changed.** Use the lab reset in the menu and start again.

## How to know it worked

`ls -l site/deploy.sh` begins with `-rwxr-xr-x`, and `./site/deploy.sh` prints `deploying`.

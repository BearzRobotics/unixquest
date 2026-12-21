# Hints

1. A script is a text file of instructions. Make it with `echo 'TEXT' > greet.dksh`,
   or open an editor with `nano greet.dksh` (save with Ctrl-O, leave with Ctrl-X).
2. `print("Hello!\n")` shows text. The `\n` at the end is the line break.
3. The words typed after the script's name arrive in a list called `args`.
   `args[0]` is the first one, and `len(args)` says how many there are.
4. Start with `var name = "world"`. Then, only `if (len(args) > 0)`, change it to
   `args[0]`.
5. Put `${name}` inside a double-quoted string to insert the variable's value.
6. Check without running: `dksh -n greet.dksh` prints nothing when the syntax is fine.
   Then try it: `dksh greet.dksh Ada` and `dksh greet.dksh`.

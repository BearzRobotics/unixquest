# Hints

1. Put the items in a list: `var items = ["Say hello", "Count to three", "Quit"]`.
2. Everything repeats until the user leaves, so use:
   ```dksh
   while (true) {
     ...
   }
   ```
3. `var choice = ui.menu(items, {title: "Main menu"})`. It is a position (0, 1 or 2),
   or `null`.
4. Use this:
   ```dksh
   if (choice == null) {
     break
   }
   ```
   Leaves the loop first, before you use `choice`.
5. `choice == 0` is Say hello, `choice == 1` counts, `choice == 2` is Quit. Use `else if`.
6. For Quit:
   ```dksh
   if (ui.confirm("Really quit?")) {
     break
   }
   ```
   Doing nothing sends you back to
   the top of the loop.
7. After the loop, outside it, `print("Goodbye\n")`.
8. Try: `printf '3\ny\n' | dksh launcher.dksh` and `printf '1\n2\n3\nn\n3\ny\n' | dksh launcher.dksh`.

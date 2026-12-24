# Hints

1. Start with a file that only prints the words: `print("${text.join(opts.args, " ")}\n")`
   would work once you have `opts`.
2. `opts` comes from `cli.parse`. Its first argument is a record that lists the
   options, written `{"upper": {"type": "bool", "short": "u", "help": "..."}, ...}`.
   Its second argument is `{"about": "one line about the script"}`.
3. The prefix is `"type": "string"` with `"default": ""`, so it is empty when not
   given.
4. `opts.upper` is `true` or `false`. Use:
   ```dksh
   if (opts.upper) {
     line = text.upper(line)
   }
   ```
5. Put the prefix in front last: `print("${opts.prefix}${line}\n")`.
6. To write a script of several lines from the command line, use a multi-line
   single-quoted string: `cat > shout.dksh <<< 'LINES'`, or an editor such as `nano shout.dksh`.
7. Check often: `dksh -n shout.dksh`, then `dksh shout.dksh -u -p 'Log: ' disk full`.

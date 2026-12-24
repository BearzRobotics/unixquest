# Hints

1. Make the file executable if you want to run it as `./shout.sh`; the trainer runs it
   with `bash` either way.
2. Start with the defaults: `upper=0` and `prefix=""`.
3. Loop:
   ```bash
   while getopts ":up:" opt; do
     case "$opt" in
       u)
         upper=1
         ;;
       p)
         prefix=$OPTARG
         ;;
       *)
         ...
         ;;
     esac
   done
   ```
4. In the `*)` branch print the usage to standard error with `>&2` and `exit 2`.
5. After the loop, `shift $((OPTIND - 1))` leaves only the words.
6. `line="$*"` joins them.
   ```bash
   if [ "$upper" -eq 1 ]; then
     line=${line^^}
   fi
   ```
   That makes them capitals.
7. End with `printf '%s%s\n' "$prefix" "$line"`.
8. Test `-u hello world`, `-up 'Log: ' disk full`, `-- -u`, `-x`, and `-p` alone.

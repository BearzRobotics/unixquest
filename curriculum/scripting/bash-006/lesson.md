# Functions: naming a piece of work

## What you will learn

- How to define a **function** with `name() { ... }` and call it like a command.
- How a function gets its **arguments** (`$1`, `$2`, `"$@"`) and why they are separate
  from the script's own.
- How a function gives back an answer: it **prints** it and the caller captures it
  with `$( ... )`; its `return N` carries only a status.
- Why you should declare a function's own variables with `local`.

## Before you start

Finish "Lists and loops". You need `for`, `"$@"`, arithmetic `$(( ))`, `if` and `exit`.

## Words you will meet

- **Function**: a named block of commands you can run many times.
- **Argument**: a value given when the function is called: in `toF 100`, `100`.
- **Return status**: the number `return N` leaves in `$?`, between 0 and 255. It is a verdict,
  not a result.
- **Command substitution**: `$( ... )`, which replaces itself with what the command inside
  printed.
- **Local variable**: a variable that exists only inside one function, made with `local`.

## Background

When you write the same lines twice, you will eventually change one copy and forget the
other. A function lets you write them once, give them a name, and use the name
everywhere:

```text
toF() {
  echo $(( $1 * 9 / 5 + 32 ))
}

toF 0 ------> prints 32
toF 100 ----> prints 212
f=$(toF -40)   f is now -40
```

Screen-reader description: the function `toF` prints the Fahrenheit value for the
number it is given. Calling it with 0 prints 32, with 100 prints 212, and writing
`f=$(toF -40)` stores what it printed in `f`.

A Bash function **does not return a value**. It returns a status (success or failure).
To hand a *result* back, print it; the caller wraps the call in `$( )`. A good function
does one thing and has a name that says what.

Inside a function `$1` is the function's first argument, not the script's. Variables are
shared with the rest of the script unless you declare them `local`.

## Walkthrough

**Step 1.** Define and call a function. Bash reads the definition first; the call comes after it:

```console
$ double() {
>   echo $(( $1 * 2 ))
> }
$ double 21
42
```

**Step 2.** Capture the printed answer with `$( )`:

```console
$ double() {
>   echo $(( $1 * 2 ))
> }
$ x=$(double 4)
$ echo "x is $x"
x is 8
```

**Step 3.** `return N` only sets the status. Use it for yes/no questions, and read it with
`if` or `$?`:

```console
$ isodd() {
>   [ $(( $1 % 2 )) -eq 1 ]
> }
$ if isodd 7; then
>   echo "7 is odd"
> fi
7 is odd
$ isodd() {
>   [ $(( $1 % 2 )) -eq 1 ]
> }
$ isodd 8
$ echo $?
1
```

**Step 4.** Several arguments, and `"$@"` for all of them. A function can loop and call other
functions. This one finds the biggest number:

```console
$ maxOf() {
>   local best=$1 x
>   for x in "$@"; do
>     if [ "$x" -gt "$best" ]; then
>       best=$x
>     fi
>   done
>   echo "$best"
> }
$ maxOf 3 9 2
9
```

**Step 5.** Scope. Without `local`, a function changes the outer variable. With it, the outer
variable is left alone:

```console
$ total=100
$ f() {
>   local total=1
>   total=$((total + 1))
>   echo $total
> }
$ f
2
$ echo $total
100
$ total=100
$ g() {
>   total=$((total + 1))
> }
$ g
$ echo $total
101
```

**Step 6.** Arithmetic is whole-number: `7 / 2` is `3`. Multiply before you divide to lose
less:

```console
$ echo $(( 7 / 2 )) $(( 37 * 9 / 5 ))
3 66
```

**Step 7.** Anything the function prints is its "answer" for the caller, so do not print
other things inside one, or print them to standard error with `>&2`:

```console
$ f() {
>   echo "working" >&2
>   echo 42
> }
$ x=$(f 2> /dev/null)
$ echo "x=$x"
x=42
```

## Your task

Write `convert.sh`. It is run as `bash convert.sh C...` with one or more whole
temperatures in degrees Celsius, and prints:

1. One line for each temperature, in the order given: `20C = 68F`. Fahrenheit is
   `c * 9 / 5 + 32` in whole-number arithmetic (so 37 gives 98, not 98.6).
2. `hottest: NC` with the highest temperature.
3. `coldest: NC` with the lowest.

With no arguments it writes `usage: convert CELSIUS...` on standard error, prints
nothing on standard output, and exits with status 2.

Structure it with functions: at least `toF`, `maxOf` and `minOf`. Each prints its result,
and the main part captures it with `$( )`. The trainer sees only the output, but a
script with these three is easy to read and fix. Use `local` for variables inside the
functions. Arguments with a leading minus, such as `-40`, are fine for `echo $(( ... ))`
and for `-gt` and `-lt` comparisons.

## If something goes wrong

- **"integer expression expected".** A function got no arguments, or one that is not a
  number. Check with `echo "[$1]"`.
- **The function prints nothing in `$( )`.** It `return`ed instead of printing, or it printed to
  standard error.
- **"command not found" for the function.** Define it *above* the line that calls it.
- **A variable has a surprising value afterwards.** The function changed an outer variable.
  Declare it `local`.
- **98.6 or a wrong figure.** Bash arithmetic is whole numbers. Multiply before dividing:
  `c * 9 / 5`.
- **The numbers have extra spaces.** Quote the call: `echo "${c}C = $(toF "$c")F"`.
- **Usage message missing.** `[ "$#" -eq 0 ]` before calling `maxOf`, which would get no
  arguments.

## How to know it worked

`bash convert.sh 0 100 -40` prints `0C = 32F`, `100C = 212F`, `-40C = -40F`, then
`hottest: 100C` and `coldest: -40C`.

## Going further

Because Bash functions cannot return values, scripts often fill a global variable instead,
or print and capture, as here. DKSH functions can `return` real values, lists and
records; see the DKSH lesson on functions. Functions defined in one file can be loaded into
another with `source file.sh`.

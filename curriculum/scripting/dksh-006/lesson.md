# Functions: naming a piece of work

## What you will learn

- How to define a **function** with `fn`, give it **parameters**, and get an answer
  back with `return`.
- Why functions make a script shorter, safer and easier to read.
- Which variables a function can see and change (**scope**).
- How to give a parameter a **default** value.

## Before you start

Finish "Lists and loops". You need `for`, lists, `len`, `int()` and `exit`.

## Words you will meet

- **Function**: a named block of code you can run many times.
- **Parameter**: a name inside the function for a value it is given. In
  `fn double(n)`, `n` is the parameter.
- **Argument**: the actual value you give when you call it: in `double(4)`, `4` is the
  argument. (Arguments to *scripts* are a similar idea.)
- **Call**: running a function: `double(4)`.
- **Return value**: what a function hands back with `return`.
- **Scope**: where a name can be seen. A name made with `var` inside a function
  exists only inside it.

## Background

When you write the same few lines twice, you will eventually change one copy and
forget the other. A function lets you write them once, give them a name, and use the
name everywhere:

```text
          fn toF(c) {
            return c * 9 / 5 + 32
          }
                |
   toF(0) ------+------> 32
   toF(100) ----+------> 212
   toF(-40) ----+------> -40
```

Screen-reader description: the function `toF` is defined once. Calling it with 0, 100
or -40 gives back 32, 212 or -40.

A good function does one thing, has a name that says what, and either *returns* a
value (a calculation) or *prints* something (a report) but rarely both. Functions that
only calculate are easy to test.

## Walkthrough

**Step 1.** Define and call a function. `return` hands back the answer:

```text
cat > t.dksh <<< 'fn double(n) {
  return n * 2
}
print("${double(4)} ${double(21)}\n")'
```

```console
$ dksh t.dksh
8 42
```

**Step 2.** A function can have several parameters, and a body of several lines. The
first `return` that runs ends the function immediately:

```text
cat > t.dksh <<< 'fn sign(n) {
  if (n < 0) {
    return "negative"
  }
  if (n == 0) {
    return "zero"
  }
  return "positive"
}
print("${sign(-3)} ${sign(0)} ${sign(4)}\n")'
```

```console
$ dksh t.dksh
negative zero positive
```

**Step 3.** Functions can use loops, and can call other functions. This one finds the
biggest number in a list:

```text
cat > t.dksh <<< 'fn maxOf(items) {
  var best = items[0]
  for (x in items) {
    if (x > best) {
      best = x
    }
  }
  return best
}
print("${maxOf([3, 9, 2])}\n")'
```

```console
$ dksh t.dksh
9
```

**Step 4.** A parameter can have a default, used when the call leaves it out:

```text
cat > t.dksh <<< 'fn hello(name = "world") {
  return "hello ${name}"
}
print("${hello()} / ${hello("Ada")}\n")'
```

```console
$ dksh t.dksh
hello world / hello Ada
```

**Step 5.** Scope. A `var` inside a function is a new, separate name. The outer one is
left alone:

```text
cat > t.dksh <<< 'var total = 100
fn f() {
  var total = 1
  total += 1
  return total
}
print("${f()} ${total}\n")'
```

```console
$ dksh t.dksh
2 100
```

Without `var`, an assignment changes the outer name, which is easy to do by mistake.
Prefer to pass values in as parameters and take answers out with `return`, and leave
the outer names alone.

**Step 6.** A function without `return` gives back `null` ("nothing"). Functions may
be written below the lines that call them:

```text
cat > t.dksh <<< 'print("${later()} ${nothing()}\n")
fn later() {
  return "ok"
}
fn nothing() {
  var x = 1
}'
```

```console
$ dksh t.dksh
ok null
```

**Step 7.** Integer division throws the fraction away. `7 / 2` is `3`. When a calculation
needs both multiplying and dividing, multiply first so that less is lost:

```console
$ print("${7 / 2} ${37 * 9 / 5}\n")
3 66
```

## Your task

Write `convert.dksh`. It is run as `dksh convert.dksh C...` with one or more whole
temperatures in degrees Celsius, and prints:

1. One line for each temperature, in the order given: `20C = 68F`. Fahrenheit is
   `c * 9 / 5 + 32` using whole-number arithmetic (so 37 gives 98, not 98.6).
2. `hottest: NC` with the highest temperature.
3. `coldest: NC` with the lowest.

With no arguments it writes `usage: convert CELSIUS...` on standard error, prints
nothing on standard output, and exits with status 2.

Structure it with functions. Define at least `toF(c)`, `maxOf(items)` and
`minOf(items)`. The trainer cannot see your functions, only the output, but a
script with these three is easy to read and fix.

Arguments arrive as text. Turn each into a number with `int(...)` and collect them in
a list: `var temps = []`, then `list.push(temps, int(a))` inside a loop over `args`.

## If something goes wrong

- **"index 0 out of range".** `maxOf([])` has no first item. The script must refuse
  an empty list of arguments *before* it calls the function.
- **"undefined variable".** A name used inside a function must exist there, or be a
  parameter, or be defined outside before the function runs.
- **A temperature prints as text with quotes or does not compare properly.** You did
  not convert with `int()`; text compares letter by letter, so `"9"` is bigger than
  `"100"`.
- **98.6 or a long number.** Both operands are whole numbers, so division is whole
  too. Multiply before dividing: `c * 9 / 5`.
- **The function prints `null`.** It has no `return`, or you printed the result of a
  function that prints.
- **A name is changed by surprise.** Inside a function, use `var` for names that
  belong to the function.

## How to know it worked

`dksh convert.dksh 0 100 -40` prints `0C = 32F`, `100C = 212F`, `-40C = -40F`, then
`hottest: 100C` and `coldest: -40C`.

## Going further

Bash functions are written `name() { ... }`, take their arguments as `$1`, `$2`, and
return only a *status*, not a value, so answers travel by printing and capturing the
output (`result=$(f 3)`). The Bash lessons cover that. DKSH also lets a function be
stored in a variable and passed to another function, for example to sort with your
own rule: `list.sort(items, fn(a, b) { ... })`.

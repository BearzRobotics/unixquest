# Testing your code with dksh --test

## What you will learn

- What a **test** is and why programmers write them.
- How to write `test "name" { ... }` blocks with `assert`, and run them with `dksh --test`.
- How to read the result: which tests passed and which failed.
- How to choose test cases that catch bugs, not only ones that pass.

## Before you start

Finish "Functions" and "try, catch, finally". You need `fn`, `return`, lists and `assert`-style
thinking: "this must be true".

## Words you will meet

- **Test**: a small piece of code that runs your code and checks the answer.
- **Assertion**: a statement that must be true. `assert(x == 3)` stops with an error if `x` is
  not 3.
- **Module**: a file of functions that other files can import. Functions marked `pub` can be
  used from outside.
- **Bug**: a mistake in code that makes it give a wrong result in some situation.
- **Edge case**: an unusual input, such as an empty list or a negative number, where code
  often breaks.

## Background

Running a script once and looking at the output shows that it works *once*. A test records what you
expect, so you can run the check again after every change. DKSH has this built in. A file may
contain blocks like this:

```text
test "the name of the test" {
    assert(1 + 1 == 2)
}
```

`dksh --test FILE` runs every `test` block. A block passes when it finishes without an error and
fails when an `assert` is false or the code raises an error. The command prints one line per test
and a total, and its exit status is 0 only when every test passed (1 when a test failed).

The lab has `stats.dksh`, a module with two public functions:

- `average(nums)` gives the whole-number average of a list of numbers, and 0 for an empty list.
- `biggest(nums)` gives the largest number in a (non-empty) list.

Your tests go in a **different** file, `test_stats.dksh`, which loads the module with
`import "./stats" as stats` and calls `stats.average(...)` and `stats.biggest(...)`.

## Walkthrough

Look at the module, then write one test file with a single test:

```console
$ cat stats.dksh
pub fn average(nums) {
	if (len(nums) == 0) {
		return 0
	}
	var total = 0
	for (n in nums) {
		total += n
	}
	return total / len(nums)
}

pub fn biggest(nums) {
	var best = nums[0]
	for (n in nums) {
		if (n > best) {
			best = n
		}
	}
	return best
}
```

Now write a test file with one test. In the dksh shell a quoted string may span several lines, so
`cat > FILE <<< '...'` can create a file in one go. (The text must not contain a single quote.
You can also use an editor such as `edit test_stats.dksh`.)

```text
cat > test_stats.dksh <<< 'import "./stats" as stats

test "average of two numbers" {
	assert(stats.average([2, 4]) == 3)
}
'
```

Then run it:

```console
$ dksh --test test_stats.dksh
ok   average of two numbers
1 passed, 0 failed
```

When a test fails, the report shows the line and the totals. Here the expectation is wrong on purpose
(the average of 2 and 4 is 3, not 99), and the exit status is 1:

```text
$ dksh --test bad_test.dksh
error: assertion failed
 --> bad_test.dksh:4:9
FAIL a wrong expectation
0 passed, 1 failed
$ echo $status
1
```

## The idea that makes tests useful

One passing test is easy. A good test set is one that **notices bugs**. This lesson checks that
directly. After you write your tests, the checker:

1. runs them against the correct `stats.dksh`: they must all pass, and there must be at least one;
2. runs them against several **broken versions** of `stats.dksh` that you cannot see. Your tests
   must fail on every one of them.

If your tests pass on a broken version, the message tells you in words what kind of bug got
through (for example "a version that does not handle a list with nothing in it"). Ask
yourself: which input would give a different answer on the broken version and the correct one?
Add a test for that input.

Think about the edge cases: an empty list, one item, all-negative numbers, numbers not in order,
and an average that is not a whole number (this one truncates, so `average([1, 2])` is 1).

## Your task

Write `test_stats.dksh` with tests for `average` and `biggest` so that they:

- pass on the correct module, and
- fail on all the broken versions the checker tries.

Run `dksh --test test_stats.dksh` yourself until everything passes. You cannot see the broken
versions, so think like a tester: what could go wrong in each function?

## If something goes wrong

- **`error: unknown name stats`.** The import line is missing or wrong. It must be
  `import "./stats" as stats`.
- **`0 passed, 0 failed`.** There is no `test` block, or its name is missing. Each one is
  `test "some name" { ... }`.
- **A test fails on the correct module.** Your expectation is wrong. Remember that `/` truncates:
  `7 / 2` is 3.
- **`error: assertion failed`.** Look at the line it points to and work out the value by hand.
- **"your tests pass on a broken version".** Add a test with an input that tells the two versions
  apart. One test per kind of bug is usually enough.
- **A syntax error in `test_stats.dksh`.** Run `dksh -n test_stats.dksh`; check braces and quotes.

## How to know it worked

`dksh --test test_stats.dksh` prints `passed` for every test and `0 failed`, and the checker
reports that your tests caught every broken version.

## Going further

Testing is not proof: it shows the bugs you thought of. Good habits: write the test for a bug
*before* fixing it, test the edges as well as the middle, and keep tests small, one idea each.
`dksh --test --filter=TEXT FILE` runs only the tests whose name contains TEXT.

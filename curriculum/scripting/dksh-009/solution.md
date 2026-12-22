# Solution

One set of tests that catches every broken version:

```text
cat > test_stats.dksh <<< 'import "./stats" as stats

test "average of two numbers" {
	assert(stats.average([2, 4]) == 3)
}

test "average of an empty list is zero" {
	assert(stats.average([]) == 0)
}

test "biggest of a list in the middle" {
	assert(stats.biggest([3, 9, 4]) == 9)
}

test "biggest of negative numbers" {
	assert(stats.biggest([-5, -2, -9]) == -2)
}
'
```

Then run it:

```console
$ dksh --test test_stats.dksh
ok   average of two numbers
ok   average of an empty list is zero
ok   biggest of a list in the middle
ok   biggest of negative numbers
4 passed, 0 failed
```

Each test is aimed at one bug: the first catches a wrong divisor, the second a missing
empty-list rule, the third a function that only returns the last item, and the fourth a wrong
starting value. Other tests can do the same job; the checker looks only at what your tests catch.

# Hints

1. Start with `import "./stats" as stats` on the first line, then one `test "name" { assert(...) }` block per idea.
2. A normal case first: `assert(stats.average([2, 4]) == 3)` and `assert(stats.biggest([3, 9, 4]) == 9)`.
3. Now the edges. What should `average([])` give? Test it. What does a version without that rule do?
4. `biggest` of numbers that are all below zero, such as `[-5, -2, -9]`, can reveal a wrong starting value.
5. Put the biggest number in the middle (`[3, 9, 4]`), not at the end. A test where the biggest one is last cannot tell a real search from "take the last one".
6. Test that the average divides by the right number: `[2, 4]` should give 3, not 2.
7. Run `dksh --test test_stats.dksh` until it says `0 failed`, then validate.

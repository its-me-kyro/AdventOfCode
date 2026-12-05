# 2020 · Day 07: Handy Haversacks

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2020/day/7

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The airline has rules for which colored bags can go inside other bags. A shiny gold bag is the focus, first from the outside and then from the inside.

## Part 1 — Problem
Count bag colors eventually containing shiny gold.

### Proposed solution / implementation approach
Reverse edges and BFS from target.

Treat each rule as directed edges from the outer bag to its possible contents. Find which outer colors can reach shiny gold through those edges; each color that can reach it counts once, regardless of the number of paths.

### Expected outcome
In the custom chain, bright white can contain shiny gold, and no other color can. Result: 1.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 1.
  - Case 1: expected 1; actual 1
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 1.
  - Case 1: expected 1; actual 1
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 1.
  - Case 1: expected 1; actual 1

## Part 2 — Problem
Count bags inside shiny gold.

### Proposed solution / implementation approach
Memoized recursion summing quantity*(1+child total).

For every child color, multiply its quantity by one plus the number of bags it must contain. Sum those contributions recursively for the shiny gold bag without counting the outer bag itself. Cache repeated subproblems where possible.

### Expected outcome
The same shiny gold bag contains two faded blue bags, neither with any children. Result: 2.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2.
  - Case 1: expected 2; actual 2
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2.
  - Case 1: expected 2; actual 2
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2.
  - Case 1: expected 2; actual 2

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.

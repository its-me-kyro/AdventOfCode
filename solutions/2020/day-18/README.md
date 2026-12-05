# 2020 · Day 18: Operation Order

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2020/day/18

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A homework sheet uses ordinary arithmetic symbols but changes the rules for choosing which operation goes first. Parentheses still group the calculation.

## Part 1 — Problem
Sum expressions evaluated left to right.

### Proposed solution / implementation approach
Recursive descent handles parentheses; fold operators in reading order.

Read each expression as numbers, operators, and nested groups. Evaluate parentheses recursively and give addition and multiplication equal precedence, so operations at the same level run left to right. Sum the values of all input lines.

### Expected outcome
Under left-to-right evaluation, 1 + 2 * 3 + 4 * 5 + 6 gives 71.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 71.
  - Case 1: expected 71; actual 71
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 71.
  - Case 1: expected 71; actual 71
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 71.
  - Case 1: expected 71; actual 71

## Part 2 — Problem
Addition has precedence over multiplication.

### Proposed solution / implementation approach
Parse additions before products or use precedence-aware shunting yard.

Keep the same grouping rules but give addition tighter precedence than multiplication. Evaluate each run of additions first at its nesting level, then multiply the results and sum over the lines.

### Expected outcome
Under addition-first evaluation, the same expression gives 231.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 231.
  - Case 1: expected 231; actual 231
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 231.
  - Case 1: expected 231; actual 231
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 231.
  - Case 1: expected 231; actual 231

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.

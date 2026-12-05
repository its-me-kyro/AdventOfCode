# 2020 · Day 06: Custom Customs

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2020/day/6

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Travel groups hand in customs forms listing positive answers by letter. The same forms can be tallied by whether anyone answered yes or whether everyone did.

## Part 1 — Problem
Sum group counts of any yes answer.

### Proposed solution / implementation approach
Union character sets within each group.

Split the forms into groups at blank lines. Within each group, take the union of all members’ answer sets so every letter counts once if anyone listed it. Sum the union sizes.

### Expected outcome
Across the five sample groups, the union sizes are 3, 3, 3, 1, and 1. Total: 11.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 11.
  - Case 1: expected 11; actual 11
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 11.
  - Case 1: expected 11; actual 11
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 11.
  - Case 1: expected 11; actual 11

## Part 2 — Problem
Count unanimous yes answers.

### Proposed solution / implementation approach
Intersect per-person sets.

Intersect the answer sets instead. A letter survives only if every member listed it, so a question omitted by even one person cannot count toward that group.

### Expected outcome
For those groups the intersection sizes are 3, 0, 1, 1, and 1. Total: 6.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 6.
  - Case 1: expected 6; actual 6
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 6.
  - Case 1: expected 6; actual 6
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 6.
  - Case 1: expected 6; actual 6

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.

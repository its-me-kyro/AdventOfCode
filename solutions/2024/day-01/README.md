# 2024 · Day 01: Historian Hysteria

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2024/day/1

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Two location lists disagree. Compare their ordered entries, then score how often each left-list location appears on the right.

## Original note from uploaded project
Pair two sorted location lists. Sum the distances, then a similarity score.

## Part 1 — Problem
Sum distances between sorted location lists.

### Proposed solution / implementation approach
Sort each column and sum paired absolute differences.

Sort both lists independently and pair elements by their indices. Add the absolute difference for each pair.

### Expected outcome
The first reproducible fixture gives 11. Exact fixture input is recorded in the test suite.

### Source code
- [Python](part-1/python/solution.py) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [Java](part-1/java/Solution.java) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [Rust](part-1/rust/solution.rs) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [TypeScript](part-1/typescript/solution.ts) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 11.
  - Case 1: expected 11; actual 11
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 11.
  - Case 1: expected 11; actual 11
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 11.
  - Case 1: expected 11; actual 11
- Java: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 11.
  - Case 1: expected 11; actual 11
- Rust: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 11.
  - Case 1: expected 11; actual 11
- TypeScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 11.
  - Case 1: expected 11; actual 11

## Part 2 — Problem
Calculate similarity score.

### Proposed solution / implementation approach
Count right-column frequencies and sum each left value times its frequency.

Count right-list occurrences by location. For every left entry, multiply its value by that frequency and sum; repeated left entries contribute repeatedly.

### Expected outcome
The first reproducible fixture gives 31. Exact fixture input is recorded in the test suite.

### Source code
- [Python](part-2/python/solution.py) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [Java](part-2/java/Solution.java) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [Rust](part-2/rust/solution.rs) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [TypeScript](part-2/typescript/solution.ts) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 31.
  - Case 1: expected 31; actual 31
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 31.
  - Case 1: expected 31; actual 31
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 31.
  - Case 1: expected 31; actual 31
- Java: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 31.
  - Case 1: expected 31; actual 31
- Rust: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 31.
  - Case 1: expected 31; actual 31
- TypeScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 31.
  - Case 1: expected 31; actual 31

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.

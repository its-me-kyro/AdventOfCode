# 2025 · Day 06: Trash Compactor

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2025/day/6

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
After falling into a sealed trash compactor, you encounter a family who can help you escape. While they work, solve their unusually arranged arithmetic worksheet.

## Part 1 — Problem
Evaluate column-oriented arithmetic problems and sum results.

### Proposed solution / implementation approach
Parse vertically aligned numbers and operator row by whitespace-separated problem columns.

Treat the whitespace-separated entries in each row as values for adjacent arithmetic problems. Match the operator at the bottom of each problem and total the results.

### Expected outcome
A two-problem custom worksheet with multiplication and addition: 107. The exact fixture and arguments are in the test runner.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 107.
  - Case 1: expected 107; actual 107
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 107.
  - Case 1: expected 107; actual 107
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 107.
  - Case 1: expected 107; actual 107

## Part 2 — Problem
Read numbers vertically by individual character columns instead.

### Proposed solution / implementation approach
Preserve original spaces; split blocks at blank columns and extract digits top-down per column, apply block operator.

Keep the original alignment. Split problems on blank character columns, then read each number vertically within a block before applying the operator.

### Expected outcome
A two-problem custom worksheet with multiplication and addition: 65. The exact fixture and arguments are in the test runner.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 65.
  - Case 1: expected 65; actual 65
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 65.
  - Case 1: expected 65; actual 65
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 65.
  - Case 1: expected 65; actual 65

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.

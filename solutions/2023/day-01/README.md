# 2023 · Day 01: Trebuchet?!

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2023/day/1

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Snow calibration notes mix text and numbers. Recover a two-digit value from the first and last readable number on each line.

## Original note from uploaded project
Build a two-digit number from the first and last digit on each line, including spelled digits.

## Part 1 — Problem
Sum two-digit calibration values from first and last numeric digit.

### Proposed solution / implementation approach
Extract digits per line and combine endpoints.

Scan for numerical digit characters. The first digit contributes the tens and the last digit contributes the ones; a single digit is used twice.

### Expected outcome
The first reproducible fixture gives 142. Exact fixture input is recorded in the test suite.

### Source code
- [Python](part-1/python/solution.py) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [Java](part-1/java/Solution.java) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [Rust](part-1/rust/solution.rs) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [TypeScript](part-1/typescript/solution.ts) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 142.
  - Case 1: expected 142; actual 142
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 142.
  - Case 1: expected 142; actual 142
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 142.
  - Case 1: expected 142; actual 142
- Java: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 142.
  - Case 1: expected 142; actual 142
- Rust: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 142.
  - Case 1: expected 142; actual 142
- TypeScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 142.
  - Case 1: expected 142; actual 142

## Part 2 — Problem
Include spelled-out digits and overlapping matches.

### Proposed solution / implementation approach
Scan every character position for digit or word starts, then take endpoints.

Also check for each digit word at every position. Do not skip forward past matches because words can overlap. Use the earliest and latest matching positions.

### Expected outcome
The first reproducible fixture gives 281. Exact fixture input is recorded in the test suite.

### Source code
- [Python](part-2/python/solution.py) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 281.
  - Case 1: expected 281; actual 281
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 281.
  - Case 1: expected 281; actual 281
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 281.
  - Case 1: expected 281; actual 281

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.

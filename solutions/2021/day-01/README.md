# 2021 · Day 01: Sonar Sweep

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2021/day/1

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A submarine’s sonar records depths along its route. Find how often the sea floor gets deeper, first one reading at a time and then with a moving window.

## Original note from uploaded project
Count how often a depth reading increases, then how often a three-reading window increases.

## Part 1 — Problem
Count increases in depth readings.

### Proposed solution / implementation approach
Compare adjacent values.

Compare each reading with the one immediately before it and count strict increases. Equal readings are not counted.

### Expected outcome
The first reproducible fixture gives 7. Exact fixture input is recorded in the test suite.

### Source code
- [Python](part-1/python/solution.py) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [Java](part-1/java/Solution.java) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [Rust](part-1/rust/solution.rs) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [TypeScript](part-1/typescript/solution.ts) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 7.
  - Case 1: expected 7; actual 7
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 7.
  - Case 1: expected 7; actual 7
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 7.
  - Case 1: expected 7; actual 7
- Java: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 7.
  - Case 1: expected 7; actual 7
- Rust: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 7.
  - Case 1: expected 7; actual 7
- TypeScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 7.
  - Case 1: expected 7; actual 7

## Part 2 — Problem
Count increases of three-value sliding sums.

### Proposed solution / implementation approach
Compare value i with i-3, since other terms cancel.

Successive windows share their middle two readings. Comparing the incoming reading with the outgoing reading tells whether the three-reading sum increased without forming the full sums.

### Expected outcome
The first reproducible fixture gives 5. Exact fixture input is recorded in the test suite.

### Source code
- [Python](part-2/python/solution.py) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 5.
  - Case 1: expected 5; actual 5
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 5.
  - Case 1: expected 5; actual 5
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 5.
  - Case 1: expected 5; actual 5

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.

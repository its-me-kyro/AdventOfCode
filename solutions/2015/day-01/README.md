# 2015 · Day 01: Not Quite Lisp

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2015/day/1

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Santa is trying to find the correct floor in a large building, using a list of directions expressed as parentheses.

## Original note from uploaded project
Walk a string of up and down steps. Report the final floor, then the first step that reaches the basement.

## Part 1 — Problem
Compute Santa's final floor from parentheses.

### Proposed solution / implementation approach
Sum +1 for opening and -1 for closing.

Ignore whitespace, and add one for an opening bracket or subtract one for a closing bracket. The final balance is the destination floor.

### Expected outcome
Example: (()) → floor 0.

### Source code
- [Python](part-1/python/solution.py) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [Java](part-1/java/Solution.java) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [Rust](part-1/rust/solution.rs) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [TypeScript](part-1/typescript/solution.ts) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): -1.
  - Case 1: expected -1; actual -1
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): -1.
  - Case 1: expected -1; actual -1
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): -1.
  - Case 1: expected -1; actual -1
- Java: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): -1.
  - Case 1: expected -1; actual -1
- Rust: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): -1.
  - Case 1: expected -1; actual -1
- TypeScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): -1.
  - Case 1: expected -1; actual -1

## Part 2 — Problem
Find the first basement entry.

### Proposed solution / implementation approach
Scan prefix sums; return the first 1-based index with value -1.

Scan from left to right while keeping the same balance. The first position where the balance reaches −1 is the requested one-based index.

### Expected outcome
Example: ()()) → first basement entry at instruction 5.

### Source code
- [Python](part-2/python/solution.py) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [Java](part-2/java/Solution.java) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [Rust](part-2/rust/solution.rs) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [TypeScript](part-2/typescript/solution.ts) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 5.
  - Case 1: expected 5; actual 5
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 5.
  - Case 1: expected 5; actual 5
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 5.
  - Case 1: expected 5; actual 5
- Java: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 5.
  - Case 1: expected 5; actual 5
- Rust: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 5.
  - Case 1: expected 5; actual 5
- TypeScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 5.
  - Case 1: expected 5; actual 5

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.

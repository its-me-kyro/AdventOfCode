# 2019 · Day 01: The Tyranny of the Rocket Equation

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2019/day/1

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
You are loading spacecraft modules and must account for the fuel they need, including the mass of the fuel itself.

## Original note from uploaded project
Turn each module mass into fuel, then keep adding fuel for the fuel itself.

## Part 1 — Problem
Sum fuel per module mass.

### Proposed solution / implementation approach
Compute floor(m/3)-2 for each mass.

For each module, divide its mass by three, round down, and subtract two. Add the results for all modules.

### Expected outcome
The combined masses 12, 14, 1969, and 100756 need 34241 units.

### Source code
- [Python](part-1/python/solution.py) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [Java](part-1/java/Solution.java) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [Rust](part-1/rust/solution.rs) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [TypeScript](part-1/typescript/solution.ts) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 34241.
  - Case 1: expected 34241; actual 34241
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 34241.
  - Case 1: expected 34241; actual 34241
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 34241.
  - Case 1: expected 34241; actual 34241
- Java: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 34241.
  - Case 1: expected 34241; actual 34241
- Rust: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 34241.
  - Case 1: expected 34241; actual 34241
- TypeScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 34241.
  - Case 1: expected 34241; actual 34241

## Part 2 — Problem
Include fuel's own fuel.

### Proposed solution / implementation approach
Repeat formula until nonpositive and accumulate positive values.

Repeat the same calculation on each positive fuel increment. Stop when the next amount is zero or negative; only positive fuel is added.

### Expected outcome
Accounting for the fuel’s own mass brings the same fixture to 51316 units.

### Source code
- [Python](part-2/python/solution.py) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [Java](part-2/java/Solution.java) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [Rust](part-2/rust/solution.rs) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [TypeScript](part-2/typescript/solution.ts) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 51316.
  - Case 1: expected 51316; actual 51316
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 51316.
  - Case 1: expected 51316; actual 51316
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 51316.
  - Case 1: expected 51316; actual 51316
- Java: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 51316.
  - Case 1: expected 51316; actual 51316
- Rust: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 51316.
  - Case 1: expected 51316; actual 51316
- TypeScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 51316.
  - Case 1: expected 51316; actual 51316

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.

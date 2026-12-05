# 2022 · Day 01: Calorie Counting

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2022/day/1

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Elves carry food for the expedition in separate groups. Find the richest food pack, then the combined supplies of the top three.

## Original note from uploaded project
Group calorie totals by elf. Report the largest, then the sum of the top three.

## Part 1 — Problem
Find highest elf calorie total.

### Proposed solution / implementation approach
Split groups at blank lines and sum each.

Sum the nonblank values in each group. Take the maximum group total rather than the maximum individual item.

### Expected outcome
The first reproducible fixture gives 24000. Exact fixture input is recorded in the test suite.

### Source code
- [Python](part-1/python/solution.py) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [Java](part-1/java/Solution.java) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [Rust](part-1/rust/solution.rs) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [TypeScript](part-1/typescript/solution.ts) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 24000.
  - Case 1: expected 24000; actual 24000
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 24000.
  - Case 1: expected 24000; actual 24000
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 24000.
  - Case 1: expected 24000; actual 24000
- Java: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 24000.
  - Case 1: expected 24000; actual 24000
- Rust: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 24000.
  - Case 1: expected 24000; actual 24000
- TypeScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 24000.
  - Case 1: expected 24000; actual 24000

## Part 2 — Problem
Sum three highest totals.

### Proposed solution / implementation approach
Sort totals or keep a size-three heap.

Use the same group sums. Keep the three largest totals and add them; sorting the totals is sufficient for puzzle-sized data.

### Expected outcome
The first reproducible fixture gives 45000. Exact fixture input is recorded in the test suite.

### Source code
- [Python](part-2/python/solution.py) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 45000.
  - Case 1: expected 45000; actual 45000
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 45000.
  - Case 1: expected 45000; actual 45000
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 45000.
  - Case 1: expected 45000; actual 45000

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.

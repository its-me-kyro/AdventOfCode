# 2022 · Day 03: Rucksack Reorganization

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2022/day/3

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Expedition bags contain items marked with letters. The elves need to identify both misplaced items and a badge shared by each group.

## Part 1 — Problem
Sum priority of common item between halves.

### Proposed solution / implementation approach
Intersect character sets of each half and map a–z/A–Z to 1–52.

Split each line at its midpoint, intersect the item types in the two halves, and add the shared item’s priority. Lowercase and uppercase have separate ranges.

### Expected outcome
The first reproducible fixture gives 157. Exact fixture input is recorded in the test suite.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 157.
  - Case 1: expected 157; actual 157
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 157.
  - Case 1: expected 157; actual 157
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 157.
  - Case 1: expected 157; actual 157

## Part 2 — Problem
Find shared badge per group of three.

### Proposed solution / implementation approach
Intersect all three sets and sum priorities.

Process lines in groups of three. Intersect all three item sets and add the badge’s priority.

### Expected outcome
The first reproducible fixture gives 70. Exact fixture input is recorded in the test suite.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 70.
  - Case 1: expected 70; actual 70
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 70.
  - Case 1: expected 70; actual 70
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 70.
  - Case 1: expected 70; actual 70

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.

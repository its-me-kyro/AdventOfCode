# 2018 · Day 07: The Sum of Its Parts

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2018/day/7

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
On a wintry coast, the elves find unassembled sleigh parts and a list of prerequisites. Help them find a valid assembly order and plan the work across several elves.

## Part 1 — Problem
Find lexicographically first topological order.

### Proposed solution / implementation approach
Use min-heap of dependency-free tasks.

Build the prerequisite set of each task. Repeatedly choose the alphabetically first incomplete task whose prerequisites are all complete. This greedily fixes each earliest possible character of the resulting order.

### Expected outcome
The published dependency graph yields CABDFE. A separate synthetic graph with two initial tasks uses the order ABCDE.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): CABDFE, ABCDE.
  - Case 1: expected CABDFE; actual CABDFE
  - Case 2: expected ABCDE; actual ABCDE
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): CABDFE, ABCDE.
  - Case 1: expected CABDFE; actual CABDFE
  - Case 2: expected ABCDE; actual ABCDE
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): CABDFE, ABCDE.
  - Case 1: expected CABDFE; actual CABDFE
  - Case 2: expected ABCDE; actual ABCDE

## Part 2 — Problem
Find completion time with multiple workers and letter-based durations.

### Proposed solution / implementation approach
Simulate completion events, releasing dependencies and assigning ready tasks.

Assign the alphabetically first ready tasks to free workers. Jump the clock to the next finishing time and mark all jobs finishing at that time done together before assigning more. Use durations equal to the alphabet position plus the base; the real puzzle uses five workers and a base of 60.

### Expected outcome
The published graph with --workers 2 --base 0 finishes at 15. The synthetic graph containing a simultaneous completion finishes at 8 with those options, or 188 under the default worker and duration settings.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 15, 8, 188.
  - Case 1: expected 15; actual 15; arguments: --workers 2 --base 0
  - Case 2: expected 8; actual 8; arguments: --workers 2 --base 0
  - Case 3: expected 188; actual 188
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 15, 8, 188.
  - Case 1: expected 15; actual 15; arguments: --workers 2 --base 0
  - Case 2: expected 8; actual 8; arguments: --workers 2 --base 0
  - Case 3: expected 188; actual 188
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 15, 8, 188.
  - Case 1: expected 15; actual 15; arguments: --workers 2 --base 0
  - Case 2: expected 8; actual 8; arguments: --workers 2 --base 0
  - Case 3: expected 188; actual 188

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.

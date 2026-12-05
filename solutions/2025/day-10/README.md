# 2025 · Day 10: Factory

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2025/day/10

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The factory machinery is offline and its startup instructions are incomplete. Deduce the fewest button presses needed to match the target lamps and counter values.

## Part 1 — Problem
Find minimum button presses to match target light states.

### Proposed solution / implementation approach
Encode buttons as XOR bitmasks; BFS states or enumerate parity subsets to minimize presses.

Each button toggles a subset of lamps. Pressing a button twice cancels its effect, so enumerate parity subsets and keep the fewest buttons whose XOR parity reaches the target pattern.

### Expected outcome
A custom three-lamp machine with buttons (0,1), (1,2), and (2): 1. The exact fixture and arguments are in the test runner.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 1, 1.
  - Case 1: expected 1; actual 1
  - Case 2: expected 1; actual 1
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 1, 1.
  - Case 1: expected 1; actual 1
  - Case 2: expected 1; actual 1
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 1, 1.
  - Case 1: expected 1; actual 1
  - Case 2: expected 1; actual 1

## Part 2 — Problem
Find minimum presses to satisfy joltage counters.

### Proposed solution / implementation approach
Solve nonnegative integer linear equations minimizing sum of button counts via branch-and-bound or ILP; verify exact solution.

Write every nonnegative count as an odd bit plus twice a smaller count. Enumerate the parity subset matching the remaining target, subtract its contributions and halve the residual. Memoize the minimum over valid residual targets.

### Expected outcome
A custom three-lamp machine with buttons (0,1), (1,2), and (2): 7. The exact fixture and arguments are in the test runner.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 7, 5.
  - Case 1: expected 7; actual 7
  - Case 2: expected 5; actual 5
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 7, 5.
  - Case 1: expected 7; actual 7
  - Case 2: expected 5; actual 5
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 7, 5.
  - Case 1: expected 7; actual 7
  - Case 2: expected 5; actual 5

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.

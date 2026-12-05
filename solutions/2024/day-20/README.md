# 2024 · Day 20: Race Condition

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2024/day/20

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A program challenges you to a timed race through a twisting internal track. A temporary collision exemption can connect sections otherwise separated by walls.

## Part 1 — Problem
Count shortcuts up to two steps saving threshold time.

### Proposed solution / implementation approach
BFS distances from start/end; enumerate endpoints within Manhattan radius and compare total cost.

Run ordinary breadth-first search from both start and finish. For each ordered pair of reachable track positions within two Manhattan steps, add the best travel time before the cheat, its wall-ignoring step count, and the best time after it. Compare that total with the ordinary finish time; count each eligible endpoint pair once.

### Expected outcome
The custom tall U-shaped track has 10 distinct cheats saving at least 100 picoseconds with a two-step limit.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 10, 1, 0, 3.
  - Case 1: expected 10; actual 10
  - Case 2: expected 1; actual 1; arguments: --saving 3
  - Case 3: expected 0; actual 0; arguments: --saving 1
  - Case 4: expected 3; actual 3; arguments: --saving 2
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 10, 1, 0, 3.
  - Case 1: expected 10; actual 10
  - Case 2: expected 1; actual 1; arguments: --saving 3
  - Case 3: expected 0; actual 0; arguments: --saving 1
  - Case 4: expected 3; actual 3; arguments: --saving 2
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 10, 1, 0, 3.
  - Case 1: expected 10; actual 10
  - Case 2: expected 1; actual 1; arguments: --saving 3
  - Case 3: expected 0; actual 0; arguments: --saving 1
  - Case 4: expected 3; actual 3; arguments: --saving 2

## Part 2 — Problem
Allow shortcuts up to 20 steps.

### Proposed solution / implementation approach
Enumerate radius-20 offsets for every reachable start cell and count qualifying ordered pairs.

Use the same distance maps, but scan offsets in a Manhattan diamond of radius twenty. Counting endpoints rather than distinct wall-crossing paths prevents multiple equivalent cheats from inflating the result.

### Expected outcome
The same custom track has 100 qualifying cheats with a twenty-step limit.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 100, 5, 0, 58.
  - Case 1: expected 100; actual 100
  - Case 2: expected 5; actual 5; arguments: --saving 3
  - Case 3: expected 0; actual 0; arguments: --saving 1
  - Case 4: expected 58; actual 58; arguments: --saving 2
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 100, 5, 0, 58.
  - Case 1: expected 100; actual 100
  - Case 2: expected 5; actual 5; arguments: --saving 3
  - Case 3: expected 0; actual 0; arguments: --saving 1
  - Case 4: expected 58; actual 58; arguments: --saving 2
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 100, 5, 0, 58.
  - Case 1: expected 100; actual 100
  - Case 2: expected 5; actual 5; arguments: --saving 3
  - Case 3: expected 0; actual 0; arguments: --saving 1
  - Case 4: expected 58; actual 58; arguments: --saving 2

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.

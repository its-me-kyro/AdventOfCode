# 2022 · Day 19: Not Enough Minerals

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2022/day/19

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Several robot blueprints describe factories that make ore, clay, obsidian and geodes. Choose the build schedule that cracks the most geodes before time runs out.

## Part 1 — Problem
Sum blueprint quality at 24 minutes.

### Proposed solution / implementation approach
DFS resource/robot states with capped resources, optimistic geode bounds and memoization.

For each possible next robot, compute how many minutes are needed to afford it and jump directly to that build. Memoize the remaining time, robots and capped stock. Discard stock that cannot be spent later, and prune only when even building one free geode robot every remaining minute cannot beat the current candidate. Multiply each best yield by its blueprint ID and sum.

### Expected outcome
At 24 minutes, the two published blueprints give a quality sum of 33.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 33, 42, 42, 60.
  - Case 1: expected 33; actual 33
  - Case 2: expected 42; actual 42; arguments: --minutes 9
  - Case 3: expected 42; actual 42; arguments: --minutes 10
  - Case 4: expected 60; actual 60; arguments: --minutes 11
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 33, 42, 42, 60.
  - Case 1: expected 33; actual 33
  - Case 2: expected 42; actual 42; arguments: --minutes 9
  - Case 3: expected 42; actual 42; arguments: --minutes 10
  - Case 4: expected 60; actual 60; arguments: --minutes 11
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 33, 42, 42, 60.
  - Case 1: expected 33; actual 33
  - Case 2: expected 42; actual 42; arguments: --minutes 9
  - Case 3: expected 42; actual 42; arguments: --minutes 10
  - Case 4: expected 60; actual 60; arguments: --minutes 11

## Part 2 — Problem
Multiply geodes of first three blueprints at 32 minutes.

### Proposed solution / implementation approach
Reuse optimized branch-and-bound at longer horizon.

Apply the same exact search to the first three available blueprints using 32 minutes. Multiply their maximum yields; a tempting immediate geode build never overrides consideration of the other feasible schedules.

### Expected outcome
At 32 minutes on the same two blueprints, the maximum yields are 56 and 62, for a product of 3472.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 3472, 6, 1, 6.
  - Case 1: expected 3472; actual 3472
  - Case 2: expected 6; actual 6; arguments: --minutes 9
  - Case 3: expected 1; actual 1; arguments: --minutes 10
  - Case 4: expected 6; actual 6; arguments: --minutes 11
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 3472, 6, 1, 6.
  - Case 1: expected 3472; actual 3472
  - Case 2: expected 6; actual 6; arguments: --minutes 9
  - Case 3: expected 1; actual 1; arguments: --minutes 10
  - Case 4: expected 6; actual 6; arguments: --minutes 11
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 3472, 6, 1, 6.
  - Case 1: expected 3472; actual 3472
  - Case 2: expected 6; actual 6; arguments: --minutes 9
  - Case 3: expected 1; actual 1; arguments: --minutes 10
  - Case 4: expected 6; actual 6; arguments: --minutes 11

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.

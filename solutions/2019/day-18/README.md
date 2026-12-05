# 2019 · Day 18: Many-Worlds Interpretation

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2019/day/18

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Keys and locked doors form a vault maze. Finding a key helps every robot, and a second arrangement divides the entrance into four starting positions.

## Part 1 — Problem
Find shortest route collecting all keys.

### Proposed solution / implementation approach
Precompute reachable key paths with door requirements, Dijkstra on positions and key bitmask.

Use shortest-path search over (robot position, key mask). For each state, a local breadth-first walk stops at newly collectible keys and cannot pass a locked door. This yields weighted edges corresponding to the shortest routes to the next keys.

### Expected outcome
In the compact example, retrieving both keys past the required door takes 8 steps.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 8, 86, 6, -1.
  - Case 1: expected 8; actual 8
  - Case 2: expected 86; actual 86
  - Case 3: expected 6; actual 6
  - Case 4: expected -1; actual -1
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 8, 86, 6, -1.
  - Case 1: expected 8; actual 8
  - Case 2: expected 86; actual 86
  - Case 3: expected 6; actual 6
  - Case 4: expected -1; actual -1
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 8, 86, 6, -1.
  - Case 1: expected 8; actual 8
  - Case 2: expected 86; actual 86
  - Case 3: expected 6; actual 6
  - Case 4: expected -1; actual -1

## Part 2 — Problem
Solve with four robots.

### Proposed solution / implementation approach
Transform center to four starts and extend state to four positions.

Use the same key-mask graph, but store all four positions. Each transition moves one robot to an available key and updates the shared inventory. Ordering the positions canonically removes states that differ only by which identical robot reached a position.

### Expected outcome
The single-entrance example modified into four starts collects all keys in 8 total steps.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 8, 24.
  - Case 1: expected 8; actual 8
  - Case 2: expected 24; actual 24
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 8, 24.
  - Case 1: expected 8; actual 8
  - Case 2: expected 24; actual 24
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 8, 24.
  - Case 1: expected 8; actual 8
  - Case 2: expected 24; actual 24

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.

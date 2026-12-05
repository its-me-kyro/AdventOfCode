# 2024 · Day 10: Hoof It

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2024/day/10

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A reindeer needs help recovering hiking routes on a volcanic island from a height map.

## Part 1 — Problem
Sum distinct height-nine endpoints reachable from each zero.

### Proposed solution / implementation approach
DP from height nine down, union reachable endpoint sets via +1 edges.

Read the grid as a directed acyclic graph. Move only north, south, east, or west to a cell exactly one unit higher. Cache the set of reachable height-nine endpoints at every cell. Union the four eligible child sets, then sum the number of distinct peaks independently for every height-zero trailhead.

### Expected outcome
A six-by-six grid saturated at height nine, rising by one with each move south or east, reaches 2 distinct peaks from its lone trailhead.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1, 2, 2, 0.
  - Case 1: expected 1; actual 1
  - Case 2: expected 2; actual 2
  - Case 3: expected 2; actual 2
  - Case 4: expected 0; actual 0
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1, 2, 2, 0.
  - Case 1: expected 1; actual 1
  - Case 2: expected 2; actual 2
  - Case 3: expected 2; actual 2
  - Case 4: expected 0; actual 0
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1, 2, 2, 0.
  - Case 1: expected 1; actual 1
  - Case 2: expected 2; actual 2
  - Case 3: expected 2; actual 2
  - Case 4: expected 0; actual 0

## Part 2 — Problem
Sum number of distinct trails.

### Proposed solution / implementation approach
Replace set union with sum of path counts.

Cache the number of trails from each cell instead of counting distinct destinations. Each nine contributes one way, and each lower cell adds the counts from its eligible neighbors. Different routes that merge are still counted separately because they reached the shared suffix from distinct prefixes.

### Expected outcome
The same branching contour fixture contains 252 complete trails, even though those trails reach only two height-nine endpoints.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1, 10, 252, 0.
  - Case 1: expected 1; actual 1
  - Case 2: expected 10; actual 10
  - Case 3: expected 252; actual 252
  - Case 4: expected 0; actual 0
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1, 10, 252, 0.
  - Case 1: expected 1; actual 1
  - Case 2: expected 10; actual 10
  - Case 3: expected 252; actual 252
  - Case 4: expected 0; actual 0
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1, 10, 252, 0.
  - Case 1: expected 1; actual 1
  - Case 2: expected 10; actual 10
  - Case 3: expected 252; actual 252
  - Case 4: expected 0; actual 0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.

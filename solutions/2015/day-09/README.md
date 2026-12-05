# 2015 · Day 09: All in a Single Night

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2015/day/9

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Santa has to visit a set of new places in one night. The elves have measured the distances, but he can choose where to start and finish.

## Part 1 — Problem
Find shortest route visiting every location exactly once.

### Proposed solution / implementation approach
Enumerate permutations or use subset DP keyed by visited set and last city.

Read the distances as undirected edges. Start a state at each city, then extend routes to unvisited neighbors. For each combination of visited cities and final city, keep only the smallest distance found so far. Any later continuation depends on that state, not on the path chosen to reach it, so a more expensive prefix cannot help. Take the smallest distance among states that visited every city.

### Expected outcome
For the published London–Dublin–Belfast distances, the shortest route is 605.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 605, 9, 14.
  - Case 1: expected 605; actual 605
  - Case 2: expected 9; actual 9
  - Case 3: expected 14; actual 14
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 605, 9, 14.
  - Case 1: expected 605; actual 605
  - Case 2: expected 9; actual 9
  - Case 3: expected 14; actual 14
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 605, 9, 14.
  - Case 1: expected 605; actual 605
  - Case 2: expected 9; actual 9
  - Case 3: expected 14; actual 14

## Part 2 — Problem
Find longest such route.

### Proposed solution / implementation approach
Use maximum instead of minimum in the same DP.

Use the same states and transitions, but retain the largest distance per state. You still visit each city once and may begin or end anywhere; do not close the path by returning to its start. Take the maximum distance after all cities have been visited.

### Expected outcome
For those same distances, the longest route is 982.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 982, 25, 14.
  - Case 1: expected 982; actual 982
  - Case 2: expected 25; actual 25
  - Case 3: expected 14; actual 14
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 982, 25, 14.
  - Case 1: expected 982; actual 982
  - Case 2: expected 25; actual 25
  - Case 3: expected 14; actual 14
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 982, 25, 14.
  - Case 1: expected 982; actual 982
  - Case 2: expected 25; actual 25
  - Case 3: expected 14; actual 14

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.

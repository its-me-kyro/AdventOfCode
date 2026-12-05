# 2016 · Day 17: Two Steps Forward

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2016/day/17

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A vault is reached through a grid of rooms. The available doors change with the route already walked, so arriving at a room twice does not restore the same choices.

## Part 1 — Problem
Find shortest route through vault doors controlled by MD5 of passcode plus path.

### Proposed solution / implementation approach
BFS on position and complete path; door state depends on path, not only coordinates.

Start at the top-left and search in breadth-first order over the entire path state. For every state, use the first four hexadecimal digits of the path-dependent digest to decide which in-bounds neighbors can be visited. The first route reaching the bottom-right is shortest; do not deduplicate positions alone.

### Expected outcome
For the public example ihgpwlah, the shortest route is DDRRRD.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): DDRRRD, DDUDRLRRUDRD, DRURDRUDDLLDLUURRDULRLDUUDDDRR, no path.
  - Case 1: expected DDRRRD; actual DDRRRD
  - Case 2: expected DDUDRLRRUDRD; actual DDUDRLRRUDRD
  - Case 3: expected DRURDRUDDLLDLUURRDULRLDUUDDDRR; actual DRURDRUDDLLDLUURRDULRLDUUDDDRR
  - Case 4: expected no path; actual no path
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): DDRRRD, DDUDRLRRUDRD, DRURDRUDDLLDLUURRDULRLDUUDDDRR, no path.
  - Case 1: expected DDRRRD; actual DDRRRD
  - Case 2: expected DDUDRLRRUDRD; actual DDUDRLRRUDRD
  - Case 3: expected DRURDRUDDLLDLUURRDULRLDUUDDDRR; actual DRURDRUDDLLDLUURRDULRLDUUDDDRR
  - Case 4: expected no path; actual no path
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): DDRRRD, DDUDRLRRUDRD, DRURDRUDDLLDLUURRDULRLDUUDDDRR, no path.
  - Case 1: expected DDRRRD; actual DDRRRD
  - Case 2: expected DDUDRLRRUDRD; actual DDUDRLRRUDRD
  - Case 3: expected DRURDRUDDLLDLUURRDULRLDUUDDDRR; actual DRURDRUDDLLDLUURRDULRLDUUDDDRR
  - Case 4: expected no path; actual no path

## Part 2 — Problem
Find longest successful route length.

### Proposed solution / implementation approach
DFS all reachable path states, stopping at goal and tracking maximum.

Explore all reachable path states using a stack. Record a route length whenever the goal is reached, but never expand that goal route. Track the maximum successful length without keeping the actual longest route in memory afterward.

### Expected outcome
For the same example, the longest successful route has length 370.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 370, 492, 830, no path.
  - Case 1: expected 370; actual 370
  - Case 2: expected 492; actual 492
  - Case 3: expected 830; actual 830
  - Case 4: expected no path; actual no path
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 370, 492, 830, no path.
  - Case 1: expected 370; actual 370
  - Case 2: expected 492; actual 492
  - Case 3: expected 830; actual 830
  - Case 4: expected no path; actual no path
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 370, 492, 830, no path.
  - Case 1: expected 370; actual 370
  - Case 2: expected 492; actual 492
  - Case 3: expected 830; actual 830
  - Case 4: expected no path; actual no path

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.

# 2025 · Day 09: Movie Theater

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2025/day/9

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
At the movie theater, the elves want a rectangular patch of colored floor tiles. Determine how large a rectangle can be formed from the listed red corners.

## Part 1 — Problem
Find largest rectangle area using two red tiles as corners.

### Proposed solution / implementation approach
Try pairs and compute inclusive area (abs(dx)+1)*(abs(dy)+1).

Try all pairs of red corners. The rectangle area uses inclusive lengths, so add one to the horizontal and vertical coordinate differences before multiplying.

### Expected outcome
A rectangular custom polygon with corners (1,1), (5,1), (5,3), and (1,3): 15. The exact fixture and arguments are in the test runner.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 15, 30.
  - Case 1: expected 15; actual 15
  - Case 2: expected 30; actual 30
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 15, 30.
  - Case 1: expected 15; actual 15
  - Case 2: expected 30; actual 30
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 15, 30.
  - Case 1: expected 15; actual 15
  - Case 2: expected 30; actual 30

## Part 2 — Problem
Require rectangle filled by red/green polygon tiles.

### Proposed solution / implementation approach
Coordinate-compress polygon boundaries and mark interior/exterior; test each candidate rectangle for no exterior cells with prefix sums.

Compress coordinates at polygon edges, mark boundary tiles, and flood-fill from outside. Build a prefix sum of exterior tiles. A candidate rectangle is valid exactly when it contains no exterior tiles.

### Expected outcome
A rectangular custom polygon with corners (1,1), (5,1), (5,3), and (1,3): 15. The exact fixture and arguments are in the test runner.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 15, 12.
  - Case 1: expected 15; actual 15
  - Case 2: expected 12; actual 12
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 15, 12.
  - Case 1: expected 15; actual 15
  - Case 2: expected 12; actual 12
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 15, 12.
  - Case 1: expected 15; actual 15
  - Case 2: expected 12; actual 12

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.

# 2017 · Day 24: Electromagnetic Moat

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2017/day/24

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Connector pieces can be linked into a bridge if touching ports match. You first want the strongest bridge, then prioritize the largest number of pieces.

## Part 1 — Problem
Find strongest bridge from port zero.

### Proposed solution / implementation approach
DFS unused indexed components matching open port, accumulating strength.

Search from port zero using a distinct identity for each physical piece, and memoize by open port and chosen pieces. Either orientation is valid when its near port matches. Add the sum of each piece’s two port numbers and keep the greatest total.

### Expected outcome
The public connector list has a strongest bridge with strength 31. A separate brute-force fixture verifies repeated connectors.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 31, 10, 0.
  - Case 1: expected 31; actual 31
  - Case 2: expected 10; actual 10
  - Case 3: expected 0; actual 0
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 31, 10, 0.
  - Case 1: expected 31; actual 31
  - Case 2: expected 10; actual 10
  - Case 3: expected 0; actual 0
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 31, 10, 0.
  - Case 1: expected 31; actual 31
  - Case 2: expected 10; actual 10
  - Case 3: expected 0; actual 0

## Part 2 — Problem
Find strongest among longest bridges.

### Proposed solution / implementation approach
Compare (length,strength) lexicographically during DFS.

Use the same legal search but compare candidates by piece count first and strength second. Equal-valued duplicates remain separate physical pieces; the search may skip interchangeable choices in one branch without treating copies as the same reusable piece.

### Expected outcome
The longest public-example bridges use four pieces, and the stronger of them has strength 19.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 19, 10, 0.
  - Case 1: expected 19; actual 19
  - Case 2: expected 10; actual 10
  - Case 3: expected 0; actual 0
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 19, 10, 0.
  - Case 1: expected 19; actual 19
  - Case 2: expected 10; actual 10
  - Case 3: expected 0; actual 0
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 19, 10, 0.
  - Case 1: expected 19; actual 19
  - Case 2: expected 10; actual 10
  - Case 3: expected 0; actual 0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.

# 2017 · Day 14: Disk Defragmentation

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2017/day/14

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A disk-maintenance job is holding up progress. Its occupancy map is encoded row by row and the programs want to measure fragmentation.

## Part 1 — Problem
Count used squares in 128 knot-hash rows.

### Proposed solution / implementation approach
Hash key-row, convert to 128 bits and sum popcounts.

Hash the supplied key followed by a dash and each row index from 0 through 127. Read the 16 digest bytes high-bit first, giving 128 occupancy bits per row. Count all set bits.

### Expected outcome
The published key flqrgnkx yields 8108 used squares.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 8108, 8184, 8202.
  - Case 1: expected 8108; actual 8108
  - Case 2: expected 8184; actual 8184
  - Case 3: expected 8202; actual 8202
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 8108, 8184, 8202.
  - Case 1: expected 8108; actual 8108
  - Case 2: expected 8184; actual 8184
  - Case 3: expected 8202; actual 8202
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 8108, 8184, 8202.
  - Case 1: expected 8108; actual 8108
  - Case 2: expected 8184; actual 8184
  - Case 3: expected 8202; actual 8202

## Part 2 — Problem
Count orthogonal regions.

### Proposed solution / implementation approach
Flood-fill connected used cells.

Start a flood fill at every still-occupied unvisited cell. Move only up, down, left or right, marking cells when queued to avoid duplicate work. The number of fills equals the number of regions.

### Expected outcome
The same key produces 1242 orthogonally connected regions.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 1242, 1126, 1102.
  - Case 1: expected 1242; actual 1242
  - Case 2: expected 1126; actual 1126
  - Case 3: expected 1102; actual 1102
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 1242, 1126, 1102.
  - Case 1: expected 1242; actual 1242
  - Case 2: expected 1126; actual 1126
  - Case 3: expected 1102; actual 1102
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 1242, 1126, 1102.
  - Case 1: expected 1242; actual 1242
  - Case 2: expected 1126; actual 1126
  - Case 3: expected 1102; actual 1102

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.

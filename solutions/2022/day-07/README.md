# 2022 · Day 07: No Space Left On Device

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2022/day/7

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A terminal log reveals the contents of a filesystem. Reconstruct directory sizes, then find what can free enough room for the next task.

## Part 1 — Problem
Sum sizes of directories at most 100000.

### Proposed solution / implementation approach
Interpret cd/ls and accumulate file sizes into ancestors.

Track the complete current path and store each file under its full pathname. This prevents repeated listings from adding a file twice. Add every file’s size to all its ancestor directories, then sum directories of size at most 100000.

### Expected outcome
The example filesystem has small-directory total 95437.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 95437, 18, 16, 100000.
  - Case 1: expected 95437; actual 95437
  - Case 2: expected 18; actual 18
  - Case 3: expected 16; actual 16
  - Case 4: expected 100000; actual 100000
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 95437, 18, 16, 100000.
  - Case 1: expected 95437; actual 95437
  - Case 2: expected 18; actual 18
  - Case 3: expected 16; actual 16
  - Case 4: expected 100000; actual 100000
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 95437, 18, 16, 100000.
  - Case 1: expected 95437; actual 95437
  - Case 2: expected 18; actual 18
  - Case 3: expected 16; actual 16
  - Case 4: expected 100000; actual 100000

## Part 2 — Problem
Find smallest directory freeing enough space.

### Proposed solution / implementation approach
Compute required deletion from capacity and current usage, minimize qualifying size.

With a 70000000 capacity and a 30000000 free-space target, required deletion is current usage minus 40000000. Among sufficient directories, choose the smallest. If already under the usage limit, the result is 0.

### Expected outcome
On the same example, the smallest sufficient directory has size 24933642.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 24933642, 8, 0, 40200001.
  - Case 1: expected 24933642; actual 24933642
  - Case 2: expected 8; actual 8
  - Case 3: expected 0; actual 0
  - Case 4: expected 40200001; actual 40200001
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 24933642, 8, 0, 40200001.
  - Case 1: expected 24933642; actual 24933642
  - Case 2: expected 8; actual 8
  - Case 3: expected 0; actual 0
  - Case 4: expected 40200001; actual 40200001
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 24933642, 8, 0, 40200001.
  - Case 1: expected 24933642; actual 24933642
  - Case 2: expected 8; actual 8
  - Case 3: expected 0; actual 0
  - Case 4: expected 40200001; actual 40200001

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.

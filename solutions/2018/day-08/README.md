# 2018 · Day 08: Memory Maneuver

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2018/day/8

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The sleigh's navigation system cannot open its license file. You inspect the file as a stream of numbers encoding a tree.

## Part 1 — Problem
Sum tree metadata.

### Proposed solution / implementation approach
Recursively parse child count and metadata count with shared cursor.

Read each node header and push a frame with its remaining child and metadata counts. Complete all child frames before consuming the node's own metadata, accumulating every entry. An explicit stack avoids a recursive call depth limit.

### Expected outcome
The published four-node tree sums to 138. An independent 1,501-node chain sums to 1,517 and tests parsing beyond ordinary recursive depth.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 138, 19, 21, 1517.
  - Case 1: expected 138; actual 138
  - Case 2: expected 19; actual 19
  - Case 3: expected 21; actual 21
  - Case 4: expected 1517; actual 1517
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 138, 19, 21, 1517.
  - Case 1: expected 138; actual 138
  - Case 2: expected 19; actual 19
  - Case 3: expected 21; actual 21
  - Case 4: expected 1517; actual 1517
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 138, 19, 21, 1517.
  - Case 1: expected 138; actual 138
  - Case 2: expected 19; actual 19
  - Case 3: expected 21; actual 21
  - Case 4: expected 1517; actual 1517

## Part 2 — Problem
Compute root value.

### Proposed solution / implementation approach
Leaves sum metadata; parents use metadata as one-based child references.

Finalize each child value before its parent. A leaf sums its entries; an internal node uses each valid one-based metadata index to select a completed child's value. Repeated selections add the same child again; zero and out-of-range references add nothing.

### Expected outcome
The published tree's root value is 66. In a synthetic fixture, repeated references to the same child and ignored invalid references give 14.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 66, 14, 21, 17.
  - Case 1: expected 66; actual 66
  - Case 2: expected 14; actual 14
  - Case 3: expected 21; actual 21
  - Case 4: expected 17; actual 17
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 66, 14, 21, 17.
  - Case 1: expected 66; actual 66
  - Case 2: expected 14; actual 14
  - Case 3: expected 21; actual 21
  - Case 4: expected 17; actual 17
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 66, 14, 21, 17.
  - Case 1: expected 66; actual 66
  - Case 2: expected 14; actual 14
  - Case 3: expected 21; actual 21
  - Case 4: expected 17; actual 17

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.

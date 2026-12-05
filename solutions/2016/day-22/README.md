# 2016 · Day 22: Grid Computing

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2016/day/22

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A storage cluster is laid out as a grid. Its usage report tells you which transfers have enough room; eventually you need to move one particular payload to the origin without discarding other data.

## Part 1 — Problem
Count viable ordered pairs of storage nodes.

### Proposed solution / implementation approach
Compare nonzero used space to each other node's available space.

Consider ordered pairs of distinct nodes. A source contributes only if it holds a positive amount of data. Count the pair whenever that amount is at most the destination’s reported available space; adjacency does not apply in this part.

### Expected outcome
In the 3×3 worked storage grid, 7 ordered pairs have enough free capacity.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 7, 3, 2, 4, 0, 2.
  - Case 1: expected 7; actual 7
  - Case 2: expected 3; actual 3
  - Case 3: expected 2; actual 2
  - Case 4: expected 4; actual 4
  - Case 5: expected 0; actual 0
  - Case 6: expected 2; actual 2
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 7, 3, 2, 4, 0, 2.
  - Case 1: expected 7; actual 7
  - Case 2: expected 3; actual 3
  - Case 3: expected 2; actual 2
  - Case 4: expected 4; actual 4
  - Case 5: expected 0; actual 0
  - Case 6: expected 2; actual 2
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 7, 3, 2, 4, 0, 2.
  - Case 1: expected 7; actual 7
  - Case 2: expected 3; actual 3
  - Case 3: expected 2; actual 2
  - Case 4: expected 4; actual 4
  - Case 5: expected 0; actual 0
  - Case 6: expected 2; actual 2

## Part 2 — Problem
Move goal data to origin.

### Proposed solution / implementation approach
Search empty-node/goal positions when capacity invariants justify reduction; otherwise track full storage states.

Search shortest paths through legal adjacent transfers. A compact state containing the free node and the goal payload’s location is valid only if capacity checks prove that every mobile payload fits in every mobile node, that two mobile payloads cannot merge, and that no wall can exchange data. In every other case, search exact states containing each node’s used amount and the goal’s location, including valid merges.

### Expected outcome
The 3×3 worked storage grid needs 7 moves to reach the origin. In a two-node synthetic check, the goal payload can move directly into an already populated origin when there is enough unused space; that takes 1 move.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 7, 3, 1, 1, -1, -1.
  - Case 1: expected 7; actual 7
  - Case 2: expected 3; actual 3
  - Case 3: expected 1; actual 1
  - Case 4: expected 1; actual 1
  - Case 5: expected -1; actual -1
  - Case 6: expected -1; actual -1
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 7, 3, 1, 1, -1, -1.
  - Case 1: expected 7; actual 7
  - Case 2: expected 3; actual 3
  - Case 3: expected 1; actual 1
  - Case 4: expected 1; actual 1
  - Case 5: expected -1; actual -1
  - Case 6: expected -1; actual -1
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 7, 3, 1, 1, -1, -1.
  - Case 1: expected 7; actual 7
  - Case 2: expected 3; actual 3
  - Case 3: expected 1; actual 1
  - Case 4: expected 1; actual 1
  - Case 5: expected -1; actual -1
  - Case 6: expected -1; actual -1

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.

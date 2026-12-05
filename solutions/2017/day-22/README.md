# 2017 · Day 22: Sporifica Virus

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2017/day/22

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A fictional carrier moves across an unbounded square grid. Every visited cell influences its next turn and changes state, and you count how often the carrier changes a cell into the designated active state.

## Part 1 — Problem
Count infections in 10000 bursts.

### Proposed solution / implementation approach
Use sparse infected set, turn left/right by state, flip and move.

Store only nondefault cells in a sparse map. At each visit, turn according to the current status, flip the cell, count transitions into the active state, and advance one grid cell. Delete entries that return to the default state.

### Expected outcome
The public three-by-three seed gives 5,587 counted transitions after the real default of 10,000 moves.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 5587, 41, 570, 0.
  - Case 1: expected 5587; actual 5587
  - Case 2: expected 41; actual 41; arguments: --bursts 70
  - Case 3: expected 570; actual 570; arguments: --bursts 1000
  - Case 4: expected 0; actual 0; arguments: --bursts 0
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 5587, 41, 570, 0.
  - Case 1: expected 5587; actual 5587
  - Case 2: expected 41; actual 41; arguments: --bursts 70
  - Case 3: expected 570; actual 570; arguments: --bursts 1000
  - Case 4: expected 0; actual 0; arguments: --bursts 0
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 5587, 41, 570, 0.
  - Case 1: expected 5587; actual 5587
  - Case 2: expected 41; actual 41; arguments: --bursts 70
  - Case 3: expected 570; actual 570; arguments: --bursts 1000
  - Case 4: expected 0; actual 0; arguments: --bursts 0

## Part 2 — Problem
Use four node states for 10 million bursts.

### Proposed solution / implementation approach
Cycle clean/weakened/infected/flagged with state-specific turn and count transitions to infected.

A cell now cycles through four statuses. Use a table for its next state and a second table for the required turn. The sparse grid remains valid because omitted coordinates always have the default status, even after a long walk.

### Expected outcome
The same seed gives 2,511,944 counted transitions after the real default of 10,000,000 moves.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 2511944, 26, 255, 0.
  - Case 1: expected 2511944; actual 2511944
  - Case 2: expected 26; actual 26; arguments: --bursts 100
  - Case 3: expected 255; actual 255; arguments: --bursts 1000
  - Case 4: expected 0; actual 0; arguments: --bursts 0
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 2511944, 26, 255, 0.
  - Case 1: expected 2511944; actual 2511944
  - Case 2: expected 26; actual 26; arguments: --bursts 100
  - Case 3: expected 255; actual 255; arguments: --bursts 1000
  - Case 4: expected 0; actual 0; arguments: --bursts 0
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 2511944, 26, 255, 0.
  - Case 1: expected 2511944; actual 2511944
  - Case 2: expected 26; actual 26; arguments: --bursts 100
  - Case 3: expected 255; actual 255; arguments: --bursts 1000
  - Case 4: expected 0; actual 0; arguments: --bursts 0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
